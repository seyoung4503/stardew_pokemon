#import <Cocoa/Cocoa.h>
#import <QuartzCore/QuartzCore.h>
#include "../platform/platform.h"
#include "../core/constants.h"
#include <mach/mach_time.h>
#include <string.h>

/* ============================================================
 *  Global state
 * ============================================================ */
static PlatformFramebuffer g_framebuffer;
static PlatformInput       g_input;
static bool                g_running = true;
static uint64_t            g_last_time;
static mach_timebase_info_data_t g_timebase;

/* ============================================================
 *  Platform exports (called by game code)
 * ============================================================ */
void platform_quit(void) {
    g_running = false;
    [NSApp terminate:nil];
}

uint64_t platform_get_ticks_us(void) {
    uint64_t t = mach_absolute_time();
    return t * g_timebase.numer / g_timebase.denom / 1000;
}

/* ============================================================
 *  GameView — custom NSView for rendering and input
 * ============================================================ */
@interface GameView : NSView
@end

@implementation GameView

- (BOOL)acceptsFirstResponder { return YES; }
- (BOOL)canBecomeKeyView      { return YES; }

- (void)keyDown:(NSEvent *)event {
    uint16_t kc = [event keyCode];
    if (kc < KEY_MAX) g_input.keys_down[kc] = true;
}

- (void)keyUp:(NSEvent *)event {
    uint16_t kc = [event keyCode];
    if (kc < KEY_MAX) g_input.keys_down[kc] = false;
}

- (void)flagsChanged:(NSEvent *)event {
    (void)event;
}

- (void)drawRect:(NSRect)dirtyRect {
    (void)dirtyRect;

    CGContextRef ctx = [[NSGraphicsContext currentContext] CGContext];
    if (!ctx) return;

    /* Create image from pixel buffer */
    CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
    CGContextRef bmpCtx = CGBitmapContextCreate(
        g_framebuffer.pixels,
        g_framebuffer.width,
        g_framebuffer.height,
        8,                                          /* bits per component */
        g_framebuffer.width * 4,                    /* bytes per row */
        cs,
        kCGImageAlphaPremultipliedFirst | kCGBitmapByteOrder32Little
    );
    CGImageRef img = CGBitmapContextCreateImage(bmpCtx);

    /* Draw scaled with nearest-neighbor interpolation */
    CGContextSetInterpolationQuality(ctx, kCGInterpolationNone);
    NSRect bounds = [self bounds];
    CGContextDrawImage(ctx, CGRectMake(0, 0, bounds.size.width, bounds.size.height), img);

    CGImageRelease(img);
    CGContextRelease(bmpCtx);
    CGColorSpaceRelease(cs);
}

@end

/* ============================================================
 *  AppDelegate
 * ============================================================ */
@interface AppDelegate : NSObject <NSApplicationDelegate, NSWindowDelegate>
@property (strong) NSWindow *window;
@property (strong) GameView *gameView;
@property (strong) NSTimer  *gameTimer;
@end

@implementation AppDelegate

- (void)applicationDidFinishLaunching:(NSNotification *)notification {
    (void)notification;

    /* Create window */
    NSRect frame = NSMakeRect(100, 100, WINDOW_WIDTH, WINDOW_HEIGHT);
    NSUInteger style = NSWindowStyleMaskTitled | NSWindowStyleMaskClosable |
                       NSWindowStyleMaskMiniaturizable;
    self.window = [[NSWindow alloc] initWithContentRect:frame
                                              styleMask:style
                                                backing:NSBackingStoreBuffered
                                                  defer:NO];
    [self.window setTitle:@"Stardew Valley"];
    [self.window setDelegate:self];
    [self.window setAcceptsMouseMovedEvents:YES];

    /* Create game view */
    self.gameView = [[GameView alloc] initWithFrame:frame];
    [self.window setContentView:self.gameView];
    [self.window makeFirstResponder:self.gameView];
    [self.window makeKeyAndOrderFront:nil];

    /* Allocate pixel buffer */
    g_framebuffer.width  = INTERNAL_WIDTH;
    g_framebuffer.height = INTERNAL_HEIGHT;
    g_framebuffer.pixels = (uint32_t *)calloc(INTERNAL_WIDTH * INTERNAL_HEIGHT, sizeof(uint32_t));

    /* Initialize timing */
    mach_timebase_info(&g_timebase);
    g_last_time = mach_absolute_time();

    /* Initialize game */
    memset(&g_input, 0, sizeof(g_input));
    game_init(&g_framebuffer);

    /* Start game loop timer at ~60Hz */
    self.gameTimer = [NSTimer scheduledTimerWithTimeInterval:1.0 / 60.0
                                                     target:self
                                                   selector:@selector(gameLoop:)
                                                   userInfo:nil
                                                    repeats:YES];
    /* Ensure timer fires during tracking loops (window dragging, etc.) */
    [[NSRunLoop currentRunLoop] addTimer:self.gameTimer forMode:NSRunLoopCommonModes];
}

- (void)gameLoop:(NSTimer *)timer {
    (void)timer;
    if (!g_running) return;

    /* Calculate delta time */
    uint64_t now = mach_absolute_time();
    uint64_t elapsed = now - g_last_time;
    g_last_time = now;
    double dt = (double)elapsed * (double)g_timebase.numer / (double)g_timebase.denom / 1.0e9;

    /* Clamp dt to prevent spiral of death */
    if (dt > 0.1) dt = 0.1;

    /* Update and render game */
    game_update(&g_input, (float)dt);
    game_render(&g_framebuffer);

    /* Update input edge detection AFTER game reads it */
    memcpy(g_input.keys_down_prev, g_input.keys_down, sizeof(g_input.keys_down));

    /* Request redraw */
    [self.gameView setNeedsDisplay:YES];
}

- (BOOL)windowShouldClose:(NSWindow *)sender {
    (void)sender;
    game_shutdown();
    g_running = false;
    free(g_framebuffer.pixels);
    [NSApp terminate:nil];
    return YES;
}

- (BOOL)applicationShouldTerminateAfterLastWindowClosed:(NSApplication *)sender {
    (void)sender;
    return YES;
}

@end

/* ============================================================
 *  main
 * ============================================================ */
int main(int argc, const char *argv[]) {
    (void)argc;
    (void)argv;

    @autoreleasepool {
        NSApplication *app = [NSApplication sharedApplication];
        [app setActivationPolicy:NSApplicationActivationPolicyRegular];

        AppDelegate *delegate = [[AppDelegate alloc] init];
        [app setDelegate:delegate];

        /* Create application menu */
        NSMenu *menubar = [[NSMenu alloc] init];
        NSMenuItem *appMenuItem = [[NSMenuItem alloc] init];
        [menubar addItem:appMenuItem];
        NSMenu *appMenu = [[NSMenu alloc] init];
        NSMenuItem *quitItem = [[NSMenuItem alloc] initWithTitle:@"Quit"
                                                          action:@selector(terminate:)
                                                   keyEquivalent:@"q"];
        [appMenu addItem:quitItem];
        [appMenuItem setSubmenu:appMenu];
        [app setMainMenu:menubar];

        [app activateIgnoringOtherApps:YES];
        [app run];
    }
    return 0;
}

# Stardew Pokemon

**순수 C**로 만든 스타듀밸리 + 포켓몬 스타일 2D 농장 RPG 게임.
외부 라이브러리 없이 macOS 시스템 API(Cocoa, CoreGraphics, AudioToolbox)만 사용합니다.

![Pure C](https://img.shields.io/badge/language-C11-blue)
![macOS](https://img.shields.io/badge/platform-macOS-lightgrey)
![No Dependencies](https://img.shields.io/badge/dependencies-none-green)

## 빌드 & 실행

```bash
# Xcode Command Line Tools만 있으면 됩니다
make
./farm_game
```

## 기능

### 엔진
- 소프트웨어 렌더러 (384x256 → 3x 스케일 = 1152x768)
- 60fps 고정 타임스텝 게임 루프
- 16x16 픽셀아트 스프라이트 (C 배열로 내장)
- 5x7 비트맵 폰트 (ASCII 전체)
- Arena 메모리 할당자
- macOS Cocoa 윈도우 + CoreGraphics blit (nearest-neighbor)

### 월드
- 64x64 타일맵 기반 농장
- 카메라 팔로우 + 맵 경계 클램핑
- 축 분리 충돌 감지
- 다양한 지형: 잔디, 흙, 물, 울타리, 돌길, 동굴

### 농사 시스템
- 경작 → 심기 → 물주기 → 성장 → 수확 사이클
- 계절별 작물 (봄: 파스닙/감자, 여름: 멜론/옥수수, 가을: 호박/콜리플라워)
- 겨울 농사 제한, 계절 전환 시 미완성 작물 고사
- 에너지 시스템 (도구 사용 시 소모, 0이면 이동 감소)

### 경제
- 골드 화폐 (시작 500G)
- 상점: 계절별 씨앗 구매, 수확물 판매
- 전투 승리 보상 (XP + 골드)

### 포켓몬 스타일 전투
- 동굴 구역에서 랜덤 인카운터
- 턴제 전투: Attack / Defend / Item / Run
- 6종 몬스터 (Slime, Bat, Rock Crab, Shadow, Skeleton, Golem)
- 레벨업 시스템 (HP/ATK/DEF 성장)
- 전투 화면 UI (HP바, 데미지 표시, 결과 메시지)

### 시간 & 계절
- 자동 시간 경과 (6AM → 2AM)
- 낮/밤 ambient 색상 변화 (새벽/낮/석양/밤)
- 4계절 순환 (각 28일)
- 수면 시 화면 페이드 전환

### NPC
- 3명의 NPC (Pierre 상점주인, Robin 이웃농부, Willy 낚시꾼)
- 자동 패트롤 AI
- 대화 시스템 (텍스트 박스 UI)

### 8비트 사운드
- 순수 C + AudioToolbox로 프로시저럴 생성
- 스퀘어웨이브/사인파/노이즈 합성
- 효과음: 공격, 회복, 수확, 물주기, 전투 인카운터, 승리 팡파레

### 세이브/로드
- 바이너리 직렬화 (`~/.farm_game/save.dat`)
- F5 세이브, F9 로드
- 전체 상태 보존 (위치, 인벤토리, 시간, 작물, 골드)

## 조작법

| 키 | 동작 |
|---|---|
| **WASD** | 이동 / 전투 메뉴 선택 |
| **E / Space** | 액션 (농사/대화/구매/전투 확인) |
| **1-6** | 인벤토리 슬롯 선택 |
| **Q / TAB** | 이전/다음 슬롯 |
| **N** | 수면 (다음 날) |
| **F5** | 세이브 |
| **F9** | 로드 |
| **ESC** | 종료 / 메뉴 닫기 |

## 프로젝트 구조

```
src/
├── platform/          # macOS 윈도우, 입력, 오디오 (Obj-C)
├── core/              # 타입, 상수, 메모리 할당자
├── rendering/         # 소프트웨어 렌더러, 스프라이트
├── world/             # 타일맵, 카메라, 맵 데이터
├── entities/          # 플레이어, 작물, NPC
├── systems/           # 입력, 인벤토리, 농사, 시간, 전투, 상점, 세이브
└── ui/                # HUD, 비트맵 폰트
```

## 기술 스택

- **언어**: C11 (게임 로직) + Objective-C (플랫폼 레이어 2개 파일)
- **렌더링**: CoreGraphics (픽셀 버퍼 → CGBitmapContext → NSView)
- **오디오**: AudioToolbox (AudioQueue, 프로시저럴 파형 합성)
- **빌드**: clang + make
- **외부 의존성**: 없음

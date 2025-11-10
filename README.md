# Scrap Escape

**프로젝트 제작 기간** : 2025.10.20 ~ 2025.11.10

# 프로젝트 소개

몬스터들을 처치하면서 맵에 있는 고철들을 모아 팔고 임무를 완수하는 게임

## 소제목

Scrap Escape

# 프로젝트 목표

- **언리얼 엔진 5**를 활용하여 **C++로** 게임의 핵심 로직을 직접 구현합니다.
- 블루프린트는 협업 도구, 프로토타이핑, UI, 애니메이션 제어 등으로 활용합니다.
- **싱글 플레이** 전용 **FPS/TPS 슈터 게임** 제작을 통해 언리얼 엔진의 기초부터 실무형 구조 설계까지 경험합니다.
- **싱글 플레이 전용** (멀티플레이, 네트워크 기능은 제외)
- **FPS 또는 TPS 시점** (프로젝트 기획에 따라 선택 혹은 전환 가능)
- C++로 주요 시스템을 설계 및 구현하되, 블루프린트로 일부 콘텐츠를 제어
- **Git LFS**를 통한 대용량 에셋 효율적 관리

# 프로젝트 구조

```less
TextRPGGAme
┗ src
  ├─ TeamProject_Team_1.sln
  │
  ├─ GameMode
  │    ├─ FPSGameModeBase.h
  │    ├─ FPSGameStateBase.h
  │    ├─ FPSGameInstance.h
  │    └─ FPSPlayerController.h
  │
  ├─ Inventory
  │    ├─ InventoryComponent.h
  │    ├─ InventoryWidget.h
  │    ├─ InventoryComponent.h
  │    ├─ InventoryGridWidget.h
  │    └─ ItemWidget.h
  │
  ├─ Item
  │    ├─ FPSItemBase.h
  │    │   ├─ IB_Healing.h
  │    │   └─ IB_Injector.h
  │    ├─ FPSItemData.h
  │    ├─ FPSItemInterface.h
  │    ├─ FPSShop.h
  │    └─ ItemSpawnData.h
  │
  ├─ HUD
  │    ├─ FPSHUD.h
  │    ├─ NotificationWidget.h
  │    ├─ NotificationType.h
  │    ├─ StatusIconType.h
  │    └─ GameOverWidget.h
  │
  ├─ Character
  │    └─ CharacterBase.h
  │        ├─ PlayerCharacter.h
  │        └─ EnemyBase.h
  │            ├─ EnemyAssassin.h
  │            ├─ EnemySoldier.h
  │            ├─ EnemyWall.h
  │            └─ EnemyZombie.h
  │
  ├─ Weapon
  │    └─ WeaponBase.h
  │        ├─ Weapon.h
  │        └─ MeleeWeapon.h
  │
  ├─ Map
  │    ├─ FPSDungeonGenerator.h
  │    ├─ HallwayActor.h
  │    ├─ FloorActor.h
  │    ├─ RoomActor.h
  │    ├─ EnemySpawnVolume.h
  │    └─ ItemSpawnVolume.h
  │
  └─ AIController
       ├─ EnemyAIController.h
       └─ EnemyAssassinAIController.h
               └─EnemyWallAIController.h
```

# 추가 구현

- 그리드 형태의 인벤토리 구현
- 여러가지 몬스터 추가
- 레벨별 랜덤한 구조의 맵 생성

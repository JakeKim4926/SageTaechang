# SageTaechang

엑셀 주문 데이터로 미수금 내역서·납품서·견적서를 만들고 법인별 단가를 관리하는 Windows 데스크톱 업무 도구입니다.

![C++](https://img.shields.io/badge/C++-MFC%20%2F%20Win32-00599C)
![SQLite](https://img.shields.io/badge/SQLite-003B57)
![PowerShell](https://img.shields.io/badge/PowerShell-Excel%20COM-5391FE)
![Windows](https://img.shields.io/badge/Windows-Desktop-0078D6)

[릴리스 노트](docs/RELEASE_NOTES.md) · [리팩토링 계획](docs/decisions/REFACTORING_PLAN.md) · [PR 기록](docs/decisions/PR_LOG.md) · [기술부채 로그](docs/DEBT_LOG.md)

## Overview

엑셀 데이터를 문서 양식에 옮기는 반복 작업을 파일 선택 → 행 확인 → 생성의 세 단계로 줄였습니다. 단가·사용자·출력 순서는 SQLite에 저장하고, 엑셀 읽기와 문서 생성은 Excel COM을 쓰는 PowerShell 스크립트가 맡습니다. UI부터 데이터 계층, 자동화 스크립트, 릴리스(현재 v2.0)까지 직접 개발했습니다.

## Engineering Highlights

### Excel 자동화 격리와 프로세스 누수 해결

엑셀 처리는 워커 스레드가 별도 PowerShell 프로세스로 실행하고 결과를 JSON 파일과 `PostMessage`로 받아, 처리 중에도 화면이 멈추지 않습니다. 남은 Excel 인스턴스 때문에 생성 시간이 4초에서 12초로 늘던 문제는 스크립트가 띄운 PID만 종료하는 방식으로 고쳐 4초대를 유지했습니다.

[워커 스레드](SageTaechang/app/ui/workflow/SageWorkflowController.cpp) · [프로세스 실행](SageTaechang/app/infra/file/SageFileUtils.cpp) · [PID 정리](SageTaechang/tools/excel-process.ps1)

### 1,873줄 View를 패널과 핸들러로 분리

메인 View가 맡던 화면과 업무 분기를 패널로 나누고, 문서 종류별 차이는 핸들러 인터페이스가 답하게 했습니다. View는 약 300줄이 되었고 워크플로 타입 분기는 23곳에서 3곳으로 줄었습니다.

[핸들러 인터페이스](SageTaechang/app/core/workflow/ISageWorkflowHandler.h) · [핸들러 등록](SageTaechang/app/core/workflow/SageWorkflowRegistry.cpp) · [진행 지표](docs/decisions/REFACTORING_PLAN.md)

### 데이터를 지우지 않는 스키마 마이그레이션

이름 일괄 변경이 테이블 이름까지 바꿔 Release 빌드에서 기존 법인·단가가 보이지 않는 문제가 생겼습니다. 시작 시 옛 테이블을 새 이름으로 잇되 새 테이블에 데이터가 있으면 건드리지 않고 옛 테이블도 지우지 않습니다.

[마이그레이션](SageTaechang/app/infra/db/SqlInitializer.cpp) · [원인 분석](docs/decisions/PR_LOG.md)

## Architecture

```mermaid
flowchart LR
    UI[UI 패널] --> WF[워크플로 핸들러]
    UI --> CTRL[워크플로 컨트롤러<br/>워커 스레드]
    CTRL --> OFFICE[Office 서비스]
    OFFICE --> PS[PowerShell 스크립트]
    PS --> XL[Excel COM · 템플릿]
    UI --> SVC[도메인 서비스<br/>단가 · 인증 · 출력 순서]
    SVC --> REPO[Repository]
    REPO --> DB[(SQLite)]
```

- **Excel은 별도 프로세스에서 다룹니다.** COM이 응답하지 않아도 앱은 멈추지 않으며, 10분을 넘기면 프로세스를 종료합니다.
- **문서 종류별 차이는 핸들러가 답합니다.** 새 문서 유형은 핸들러 추가로 확장합니다.

## Agentic Development

![Loop Design](docs/images/loop-design.png)

- **지침** — 승인 전 코드 작성 금지, 추측값 금지, 최소 변경 ([CLAUDE.md](CLAUDE.md), 공통 원칙은 [AGENTS.md](AGENTS.md))
- **지침** — 코딩 규칙·파일 배치·Git 절차를 담은 로컬 skill (저장소 미포함)
- **수동 검토** — 빌드와 화면 확인은 개발자가 직접 하고 결과를 [PR 기록](docs/decisions/PR_LOG.md)에 남김
- **수동 기록** — 범위 밖으로 남긴 위험을 [기술부채 로그](docs/DEBT_LOG.md)에 등재

훅·CI·자동 테스트 같은 강제 게이트는 없습니다. 규칙 준수는 사람의 검토에 의존합니다.

## Testing & Verification

자동 테스트는 없으며, 아래 항목을 실제 업무 파일로 수동 검증하고 결과를 기록했습니다.

- **Excel 누수** — 연속 생성 3회 소요 시간으로 판정 ([PR 기록](docs/decisions/PR_LOG.md))
- **대용량 표** — 690행 파일을 구간별로 측정해 행당 메시지를 10회에서 1회로 축소, 적용 후 재측정은 미실시 ([기술부채 로그](docs/DEBT_LOG.md))
- **마이그레이션** — 실제 DB 파일로 기존 데이터 복원 확인 ([PR 기록](docs/decisions/PR_LOG.md))
- **빌드·화면** — 변경마다 개발자가 확인

```powershell
MSBuild.exe SageTaechang\SageTaechang.vcxproj /p:Configuration=Debug /p:Platform=x64 /m
```

## Getting Started

**필수 환경**: Windows 10 이상, Visual Studio(C++ 데스크톱 개발, MFC, v145 toolset), Microsoft Excel

`SageTaechang.slnx`를 열어 빌드하면 `Debug_x64/` 등 구성별 폴더에 실행 파일과 `tools/`가 배치되고, 첫 실행 시 SQLite DB가 만들어집니다.

**공개 환경의 제약**: 문서 템플릿은 회사 보안 자료라 저장소에 없습니다. `SageTaechang/templates/`에 직접 두지 않으면 데이터 로드와 단가 관리만 동작하고 문서 생성은 실패합니다.

**보안 주의**: 첫 실행 시 소스에 고정된 기본값으로 관리자 계정이 생성됩니다. 사용 전에 비밀번호를 변경하세요.

## Limitations

- **자동 테스트 부재** — 회귀 확인이 수동 검증에 의존합니다.
- **비밀번호 해시** — 솔트 없는 SHA-256이라 단일 PC 사내 사용을 넘는 환경에는 맞지 않습니다.
- **계층 의존 위반** — 워크플로 컨트롤러와 일부 패널이 UI에서 infra 계층을 직접 호출합니다.

## Documentation & License

상세 기록은 [디자인 계획](docs/decisions/DESIGN_PLAN.md), [리팩토링 계획](docs/decisions/REFACTORING_PLAN.md), [UI 진행 기록](docs/decisions/UI_PROGRESS.md)에 있습니다.

저장소는 공개 상태이지만 오픈소스 라이선스는 부여하지 않았습니다. Copyright (c) 2026 Jake_Kim. All rights reserved.

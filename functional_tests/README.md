# Eigen 기능 검증

수정 후 제품에서 원본 행렬식 검사를 실행하고, 제품 함수에 실제로 진입했는지 기록합니다. 첫 대상은 LU 모듈입니다.

## 폴더

| 위치 | 내용 |
|---|---|
| `Eigen/` | 제품 커밋 `d0af77d2dde283811ff7f89fcfbd7587db61cc92`의 헤더 |
| `functional_tests/lu/test_determinant_modi.cpp` | 원본 검사 중 이번에 실행할 두 식과 실행 진입점 |
| `functional_tests/lu/lu_support.hpp` | 난수 입력 생성 함수, 수치 비교 및 결과 기록 |
| `functional_tests/lu/run_lu.sh` | GCC 빌드, 테스트 실행, gcov 결과 집계 |
| `functional_tests/report/` | OpenCV와 같은 고객 엑셀 양식 및 보고서 생성 도구 |
| `data/upstream/` | 커밋 `562cfe6bd5a93e133229ba824f09b6a228740306`의 대조용 원본 파일. 컴파일 시 포함 경로에서 제외 |
| `report/lu/run_*/` | 실행할 때마다 생성하는 결과 폴더 |

추가 모듈은 OpenCV와 같이 `functional_tests/core/`, `functional_tests/qr/` 등의 형식으로 구성합니다. 각 모듈에서 필요한 테스트 보조 구현만 해당 모듈의 `*_support.hpp` 또는 `*_support.cpp`에 둡니다.

## 실행

Linux 또는 WSL에서 Eigen 저장소 루트로 이동합니다. Bash, C++17을 지원하는 GCC, 같은 버전의 gcov(JSON 형식 지원), gzip, jq 1.6 이상이 필요합니다.

엑셀 보고서는 호스트의 `/usr/bin/python3`와 `openpyxl`을 사용합니다. Ubuntu에서 패키지가 없으면 `sudo apt install python3-openpyxl`로 설치합니다. 다른 인터프리터를 쓰려면 `REPORT_PYTHON`에 경로를 지정합니다.

```bash
bash functional_tests/lu/run_lu.sh
```

x86-64 WSL에서 컴파일러와 SDK를 별도로 지정하지 않으면 OpenCV와 같은 경로의 Yocto ARM64 SDK를 자동으로 불러옵니다. 다른 위치에 설치했다면 해당 SDK를 먼저 불러오세요. 설정과 실행을 나누어 진행하는 예시는 아래와 같습니다. SDK에 `qemu-aarch64`, 대상용 gcov 및 커버리지 런타임(libgcov)이 있어야 합니다. gcov를 별도로 지정할 때는 실행 전 `export GCOV=/경로/aarch64-oe-linux-gcov`를 설정합니다.

```bash
source /usr/local/tda4x_yocto_sdk_10.1.0/environment-setup-aarch64-oe-linux
bash functional_tests/lu/run_lu.sh
```

## 무엇을 확인하는가

원본 `data/upstream/test/determinant.cpp`의 26~27행 및 57~58행에서 선택했습니다. 난수 시드는 12345로 고정합니다. 두 규격에 두 검사를 적용하고 10회 반복하여 총 40회 비교합니다.

| 원본 줄 | 검사 | 입력 |
|---|---|---|
| 26 | 단위행렬의 행렬식이 1인지 확인 | 1×1 float, 2×2 double |
| 27 | 두 행렬을 곱한 뒤 구한 행렬식이 각각의 행렬식을 곱한 값과 일치하는지 확인 | 같은 두 규격의 난수 행렬 |

행·열 교환, 빈 행렬, 3×3 이상 및 동적 크기는 이번 실행 범위에서 제외했습니다. 원본 전체 테스트를 실행할 때와 난수 소비 순서는 다를 수 있습니다.

입력 생성에 필요한 `DenseBase::setRandom()`, `DenseBase::Random(Index, Index)`, `scalar_random_op`와 관련 traits는 원본 `Random.h`에서 이름과 정의를 그대로 가져왔습니다. 실수 비교는 원본 `main.h`의 허용 오차(float 1e-3, double 1e-6)로 제품의 `internal::isApprox`를 호출합니다. 제품의 `Eigen/Core`와 `Eigen/src/LU/Determinant.h`를 직접 포함하며 테스트용 단언은 활성 상태로 유지합니다.

## 결과 읽기

실행이 끝나면 화면에 출력된 폴더의 `summary.json`을 확인합니다.

40회 관측이 모두 기록되면 같은 폴더에 `lu_test_determinant_unit_test.json`과 `SWUnitTestReport.xlsx`를 생성합니다. 행렬 규격 2종 × 검사식 2개를 4개 시험 항목으로 집계하며 각 항목은 10회 반복합니다. 한 번이라도 값이 다르면 해당 항목은 실패입니다. 빌드 실패나 관측 누락 시에는 완성 보고서를 생성하지 않습니다. 보고서 생성 상태는 요약의 `report`, 오류는 `report.log`에서 확인합니다.

| 항목 | 확인 기준 |
|---|---|
| `build` | `PASS`이면 컴파일과 링크 완료. 오류 원문은 `build.log` |
| `functional` | `PASS`이면 예정한 40회 비교가 모두 일치. `observations.csv`에 입력 규격, 원본 줄, 실제값, 기대값, 판정 기록 |
| `coverage` | `CONFIRMED`이면 지정한 세 함수의 본문 실행을 모두 확인. gcov가 기록한 결과는 `targets`, 원자료는 `*.gcov.json.gz` |

실행 확인 위치는 제품 `Eigen/src/LU/Determinant.h`의 112행(공통 진입 함수), 43행(1×1 계산), 52행(2×2 계산)입니다. `line_hits`는 해당 줄 실행 횟수입니다. `NO_HIT`는 측정값 0, `NO_DATA`는 측정 자료 없음입니다. 보조 함수는 이 세 항목의 집계에서 제외합니다. 이 결과로 Eigen 전체 함수 커버리지를 산출할 수는 없습니다.

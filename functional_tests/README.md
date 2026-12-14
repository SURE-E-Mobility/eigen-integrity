# Eigen 기능 검증

수정 후 제품에서 Eigen 원본 테스트의 검사식을 실행하고 제품 함수 본문의 실행 여부를 기록합니다.

## 폴더

| 위치 | 내용 |
|---|---|
| `Eigen/` | 제품 커밋 `d0af77d2dde283811ff7f89fcfbd7587db61cc92`의 헤더 |
| `functional_tests/<모듈>/test_*_modi.cpp` | 모듈별로 선택한 원본 검사식과 실행 진입점 |
| `functional_tests/test_support.hpp` | 공통 난수 입력 생성 함수, 원본 수치 비교 기준, 결과 기록 |
| `functional_tests/<모듈>/run_<모듈>.sh` | 모듈의 GCC 빌드, 테스트 실행, gcov 결과 집계 |
| `functional_tests/report/` | OpenCV와 같은 고객 엑셀 양식 및 보고서 생성 도구 |
| `data/upstream/` | 커밋 `562cfe6bd5a93e133229ba824f09b6a228740306`의 대조용 원본 파일. 컴파일 시 포함 경로에서 제외 |
| `report/<모듈>/run_*/` | 실행할 때마다 생성하는 결과 폴더 |

각 모듈의 `cases.json`에 원본 검사 위치와 gcov 확인 대상을 기록합니다. 제품에서 빠진 입력 생성용 `Random()`·`setRandom()`의 사용 범위는 원본 `Random.h`에서 가져왔습니다. 행렬 비교에 필요한 `DenseBase::isApprox`는 원본 `Fuzzy.h`를 테스트용 `functional_tests/support/`에서 포함합니다. 비교식과 허용 오차는 원본 테스트 기준을 적용합니다.

## 실행

Linux 또는 WSL에서 Eigen 저장소 루트로 이동합니다. Bash, C++17을 지원하는 GCC, 같은 버전의 gcov(JSON 형식 지원), gzip, jq 1.6 이상이 필요합니다.

엑셀 보고서는 호스트의 `/usr/bin/python3`와 `openpyxl`을 사용합니다. Ubuntu에서 패키지가 없으면 `sudo apt install python3-openpyxl`로 설치합니다. 다른 인터프리터를 쓰려면 `REPORT_PYTHON`에 경로를 지정합니다.

```bash
bash functional_tests/lu/run_lu.sh
```

원본 Eigen의 행렬식 시험을 사용하려면 아래 명령을 실행합니다.

```bash
bash functional_tests/lu/run_lu.sh --original-determinant
```

`functional_tests/lu/determinant.cpp`는 원본 커밋 `562cfe6bd5a93e133229ba824f09b6a228740306`의 `test/determinant.cpp`와 동일합니다. `lu_support.hpp`와 `lu_support.cpp`가 시험을 지원하고, `lu/support/main.h`와 `lu/support/Eigen/LU`가 원본의 include를 현재 시험 도구 및 제품 헤더에 연결합니다.

원본의 6개 하위 시험을 시드 12345로 10회 반복합니다. 실행 중 진행률의 분모는 비교 470회의 상한입니다. 난수로 선택한 가변 크기가 1×1인 반복에서 원본 코드가 조기 반환하면, 그 반복에서 적용되는 비교 2회만 기록합니다. 결과는 `summary.json`의 `test_config`와 별도 이름의 단위 시험 JSON으로 구분합니다.

터미널에 빌드, 시험 실행, 보고서 생성, 커버리지 집계 순서가 표시됩니다. 시험 실행 중 진행률은 완료된 비교 수를 기준으로 계산합니다. 빌드와 보고서·커버리지 집계에서는 경과 시간이 표시됩니다.

LU는 선택한 시험의 소스 파일을 WSL 내부 `/tmp`에서 순차 컴파일하고 한 실행 파일로 링크합니다. 터미널에 현재 컴파일 중인 파일과 순번이 표시됩니다. 최종 JSON·엑셀·gcov 결과는 기존 결과 폴더에 저장되며, 커버리지는 소스별 gcov 결과를 합산합니다.

x86-64 WSL에서 컴파일러와 SDK를 별도로 지정하지 않으면 OpenCV와 같은 경로의 Yocto ARM64 SDK를 자동으로 불러옵니다. 다른 위치에 설치했다면 해당 SDK를 먼저 불러오세요. 설정과 실행을 나누어 진행하는 예시는 아래와 같습니다. SDK에 `qemu-aarch64`, 대상용 gcov 및 커버리지 런타임(libgcov)이 있어야 합니다. gcov를 별도로 지정할 때는 실행 전 `export GCOV=/경로/aarch64-oe-linux-gcov`를 설정합니다.

```bash
source /usr/local/tda4x_yocto_sdk_10.1.0/environment-setup-aarch64-oe-linux
bash functional_tests/lu/run_lu.sh
```

## 모듈별 검증 범위

LU부터 실행하고 같은 방식으로 다른 모듈을 실행합니다. 각 행의 시험 건수는 10회 반복 전 기준입니다.

| 모듈 | 원본 테스트 | 이식한 검사 | 시험 건수 |
|---|---|---|---:|
| LU | `determinant.cpp`, `lu.cpp`, `inverse.cpp`, `inplace_decomposition.cpp`, `prec_inverse_4x4.cpp` | 행렬식, 부분 피벗 분해·풀이, 역행렬, 제자리 분해, 4×4 순열행렬 역행렬 | 297 |
| Core | `product_small.cpp:14–31,294` | 고정·동적 크기 벡터의 곱 | 2 |
| Cholesky | `cholesky.cpp:56–88,500` | 2×2 실수 행렬의 LLT 분해 후 원래 행렬 복원 | 1 |
| Geometry | `geo_homogeneous.cpp:13–40,122` | 3차원 벡터의 동차좌표 변환 및 복원 | 2 |
| Householder | `householder.cpp:13–44,139` | 2×2 케이스에서 반사 전후 벡터 노름 비교 | 1 |
| Jacobi | `jacobi.cpp:14–58,63` | 3×3 실수 행렬에서 좌·우 회전의 행·열 결과 비교 | 4 |
| QR | `qr_colpivoting.cpp:250–282,344` | 동적 크기 실수 행렬의 절대 행렬식과 로그 절대 행렬식 비교 | 2 |
| SVD | `jacobisvd.cpp:62–69,136` | 3×3 단위행렬의 특이값 검사 | 1 |

각 모듈은 시드 12345로 시작합니다. 전체 upstream 스위트와는 난수 소비 순서가 다를 수 있습니다. `misc`와 `plugins`는 구현 보조 디렉터리로, 모듈 실행 목록은 위 표를 따릅니다.

### LU 상세

| 원본 | 반영 범위 | 시험 건수 | 비교 횟수 |
|---|---|---:|---:|
| `determinant.cpp` | 고정·동적·복소수 크기, 행·열 교환, 전치·수반, 행 연산과 빈 블록 | 49 | 490 |
| `lu.cpp`, `solverbase.h` | 부분 피벗 분해 복원, 일반·전치·수반 풀이, 조건수, 초기화 전 단언 | 75 | 750 |
| `inverse.cpp` | 고정·동적·복소수 역행렬, 특이행렬 판정, 블록, 중첩 대입 단언, 빈 RHS | 158 | 1,580 |
| `inplace_decomposition.cpp` | `PartialPivLU<Ref<...>>` 고정·동적 크기 두 케이스 | 12 | 120 |
| `prec_inverse_4x4.cpp` | 실수·복소수 세 유형에 원본 순열 24개씩 적용 | 3 | 720 |

동적 행렬식 호출은 원본 입력 범위 중 1×1과 5×5를 선택해 조기 반환과 일반 경로를 모두 확인합니다. 검사 함수의 연산·비교식은 원본과 같습니다. `cases.json`은 24개 제품 실행 확인 위치를 기록합니다. 64원소를 넘는 행렬은 CSV에서 크기와 노름으로 표시하며, 판정에는 전체 행렬을 사용합니다.

`lu/support/`에 `check_solverbase`, `matrix_l1_norm`, `createRandomPIMatrixOfRank`와 입력 생성에 필요한 원본 `HouseholderQR.h`를 둡니다. 제품의 `rcond()`가 사용하는 `Select.h`와 `CwiseUnaryView.h`도 여기에 원본 정의로 제공합니다. 원본 파일은 `data/upstream/`에서 대조할 수 있습니다. `FullPivLU` 검사는 해당 제품 구현이 삭제됐고, 정밀도 난수 시험은 이를 입력 선별에 사용하므로 이번 실행 목록에서 제외했습니다. `dontalign.cpp`의 전역 비정렬 설정은 별도 빌드가 필요합니다.

나머지 모듈 실행 예시는 다음과 같습니다. 직전 모듈이 실패해도 다른 모듈의 실행을 계속하고 최종 실패 상태를 반환합니다.

```bash
status=0
for module in core cholesky geometry householder jacobi qr svd; do
    bash "functional_tests/$module/run_$module.sh" || status=1
done
(exit "$status")
```

## 결과 읽기

각 실행 폴더에 `summary.json`과 가능한 단계까지의 로그가 남습니다. 테스트가 정상 종료했고 관측이 모두 있으면 고객 형식의 `*_unit_test.json`과 `SWUnitTestReport.xlsx`를 생성합니다. 관측값이 한 번이라도 기준을 벗어나면 해당 시험 항목은 실패입니다. 엑셀은 고객 제공 템플릿과 생성 스크립트를 그대로 사용합니다.

| 파일 | 확인 기준 |
|---|---|
| `summary.json` | 빌드·시험·보고서 상태, `targets`의 제품 함수별 실행 위치와 횟수 |
| `observations.csv` | 반복별 실제값·기대값 및 원본 줄. 원본 파일은 모듈의 `cases.json` 참고 |
| `*.gcov.json.gz` | 제품 실행 계측 원자료. `NO_HIT`는 0회, `NO_DATA`는 측정 항목 없음 |

실행 확인은 모듈마다 지정한 함수에 한정됩니다.

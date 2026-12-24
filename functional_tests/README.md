# Eigen 기능 검증

원본 Eigen `test/` 파일 하나에 브랜치의 시험 파일 하나를 대응시킵니다. 원본 이름 앞에 `test_`를 붙입니다. 시험 지원 헤더 연결이나 케이스 조정이 들어간 파일은 끝에 `_modi`를 붙여 `test_<원본 이름>_modi.cpp`로 관리합니다. 변경 위치와 적용 범위는 `[VERIFICATION]` 주석에 기록합니다. 원본 기준은 Eigen 커밋 `562cfe6bd5a93e133229ba824f09b6a228740306`이며, 저장소 루트의 `data/upstream/`에는 이전에 발췌한 참고 소스와 공통 시험 지원 헤더가 있습니다.

- `support/support.hpp`와 `support/support.cpp`는 입력 생성, 비교, 결과 기록 등 공통 시험 지원 코드입니다. 템플릿은 헤더에 둡니다.
- `cases.json`은 시험별 원본 검사 위치, 반복 횟수와 커버리지 확인 위치를 관리합니다.
- `report/`는 고객 엑셀 양식과 리포트 생성 코드입니다.

## 시험 선별 기준

`feature/oss_verification`의 `Eigen/src/`에 구현이 남아 있는 기능을 대상으로 원본 검사를 선별합니다. 선언만 남은 기능이나 삭제된 구현을 직접 검사하는 케이스는 제외합니다. 같은 파일에 유효한 다른 검사가 있으면 해당 검사와 원본 줄 번호를 유지합니다.

- `support/`와 `data/upstream/`에서 가져온 코드는 검증 대상과 커버리지 집계에서 제외합니다. `Random.h`는 입력 생성, `Fuzzy.h`는 결과 비교, `HouseholderQR.h`는 역행렬 및 열 피벗 QR 시험의 입력 구성에만 사용합니다.
- `rand`는 제품의 정수, half, 복소수 및 bool 난수 생성을 검사합니다. 지원 코드에 있는 행렬 `Random()`의 범위 검사는 제외합니다.
- `lu`와 `cholesky`의 조건수 추정 함수 `rcond()`는 제품에 남아 있습니다. 조건수 추정 과정에 필요한 `Select.h`와 `CwiseUnaryView.h`는 시험용 의존성입니다. 이 결과는 해당 의존성을 제공한 환경에서의 확인이며, 제품만으로 빌드할 수 있다는 근거로 사용하지 않습니다.

## 실행

### 20차 일괄 시험

19차까지 확인한 제품 함수는 3,711개 중 3,285개입니다. 남은 426개 중 88개를 대상으로
기존 19개 파일과 새 `test_stable_norm_modi.cpp`에 검사 그룹 32개를 추가했습니다.
아래 수치는 실행 계획이며 실제 확인한 함수 수는 결과를 대조한 뒤 집계합니다.

Yocto ARM64 SDK 설정 후 저장소 루트에서 실행합니다.

```bash
bash functional_tests/run_batch.sh --batch20
```

| 실행 그룹 | 신규 대상 함수 | 추가 비교 | 전체 비교 |
|---|---:|---:|---:|
| bfloat16_float | 14 | 160 | 2,650 |
| half_float | 9 | 90 | 1,630 |
| array_cwise | 11 | 110 | 3,800 |
| rand | 4 | 4 | 2,824 |
| dynalloc | 11 | 7 | 1,006 |
| dense_storage | 4 | 5 | 1,205 |
| blasutil | 7 | 60 | 7,680 |
| packetmath_neon | 8 | 70 | 620 |
| stable_norm | 2 | 60 | 60 |
| adjoint | 2 | 50 | 650 |
| diagonal | 1 | 10 | 650 |
| resize | 2 | 2 | 14 |
| commainitializer | 1 | 1 | 17 |
| constructor | 1 | 2 | 17 |
| rvalue_types | 2 | 30 | 330 |
| basicstuff | 1 | 20 | 1,620 |
| mapstride | 2 | 20 | 6,600 |
| selfadjoint | 2 | 20 | 160 |
| product_small | 3 | 30 | 424 |
| permutationmatrices | 1 | 20 | 782 |
| 합계 | 88 | 771 | 32,739 |

- 원본 stable_norm.cpp의 184~191행에서 정규화 검사 6개를 선별했습니다. 큰 값과 작은 값은 double 범위 내에서 구성했습니다. stableNorm 구현이 필요한 193~194행은 제외했습니다.
- 나머지 그룹은 원본의 비교 기준 또는 입력을 응용한 확장 검사입니다. 원본 참고 행은 검사 설계의 출처입니다. 예를 들어 bfloat16의 증감 검사는 half_float.cpp를 참고했습니다.
- packetmath_neon은 기존 packetmath와 소스 파일을 공유합니다. 이번 명령은 NEON 별도 그룹만 실행합니다.
- 같은 줄에 정의되는 배열 연산자와 binaryExpr는 gcov에 기록된 함수명으로도 구분합니다. 기호가 일치하지 않으면 해당 줄의 다른 함수가 실행돼도 NO_DATA로 남깁니다.
- `report/batches/batch_*/results.tsv`에 그룹별 판정, `targets.tsv`에 20차 대상 ID와 실행 위치가 기록됩니다. 각 시험의 JSON과 엑셀은 해당 실행 폴더에 남습니다. 마지막에 표시되는 압축 파일은 로그와 커버리지 자료를 포함합니다.

### 19차 일괄 시험

아래는 19차 당시 비교 횟수입니다. 20차 코드에서 19차 명령을 사용하면 array_cwise와 packetmath_neon의 추가 비교 180건도 실행됩니다.

18차 재확인까지 제품 함수 3,711개 중 3,251개에서 실행 근거를 확인했습니다.
나머지 460개 중 33개를 확인하기 위해 기존 원본 시험의 입력과 비교 항목을 확장했습니다.
새 검사에 표시된 원본 행은 참고한 검사 위치입니다. 확장한 검사는 별도 이름으로 기록합니다.

```bash
bash functional_tests/run_batch.sh --batch19
```

| 실행 그룹 | 추가 확인 내용 | 신규 대상 함수 | 추가 비교 | 전체 비교 |
|---|---|---:|---:|---:|
| lu_preallocated | lu()로 분해한 행렬의 복원 | 1 | 10 | 30 |
| packetmath_neon | 읽기 전용 로드, 동일 값 저장, 부호 비트 반전 | 3 | 30 | 550 |
| special_numbers | 복소수 실수부와 허수부의 무한대 및 NaN 판정 | 2 | 400 | 3,000 |
| array_cwise | 정수 시프트, 유효 자릿수, 복소수 함수, 차이 및 비교 연산 | 26 | 150 | 3,690 |
| jacobisvd | 임계값에 따른 계수와 0이 아닌 특이값의 개수 | 1 | 20 | 962 |
| 합계 | | 33 | 610 | 8,232 |

기존 장시간 시험인 `lu`와 `packetmath`는 실행하지 않습니다. 누적 비교 건수는
다섯 실행 그룹의 이전 결과를 교체해 계산합니다. `targets.tsv`는 이번 33개 ID만
집계합니다. 개별 시험의 `summary.json`에는 기존 확인 위치도 함께 남습니다.
함수 진입을 확인할 때는 gcov 함수명과 정의 범위를 대조합니다.

### 18차 일괄 시험

아래 표는 18차 재확인까지의 결과입니다. 현재 `--batch18`을 다시 실행하면
19~20차에 추가된 비교를 포함해 33,181건을 비교합니다.
지정 ID 집계는 18차의 114개로 유지됩니다.

Yocto ARM64 SDK를 설정한 WSL에서 저장소 루트로 이동해 실행합니다.

```bash
bash functional_tests/run_batch.sh --batch18
```

17차 미확인 목록에서 NEON 41개와 원본 호출 후보 86개를 검토했습니다.
NEON 41개와 나머지 후보 73개에 대해 15개 원본 시험 파일의 검사를 확장했습니다.
기존 시험과 같은 파일을 사용하며 재확인용 검사를 포함한 새 검사 그룹은 63개입니다.
원본에 직접 대응하는 검사가 없는 항목은 원본의 입력 또는 비교 방식을 응용했습니다.
예를 들어 `packetmath.cpp` 170행은 숫자 변환을 검사합니다. 이를 응용한
`preinterpret` 검사는 변환 전후의 모든 바이트가 같은지 비교합니다.
원본 행 번호는 확장에 참고한 위치이며, 기존 원본 검사 수와 추가 비교 횟수는 구분합니다.

| 실행 그룹 | 확인 내용 | 신규 대상 함수 | 추가 비교 | 전체 비교 |
|---|---|---:|---:|---:|
| lu_preallocated | LU 사전 할당 및 초기화 전 접근과 행렬 복원 | 1 | 20 | 20 |
| half_float | 복소수 변환 및 half와 원시 저장값의 초기 비트 | 2 | 30 | 1,540 |
| bfloat16_float | 복소수 변환, 유한값 판정, 나머지 연산 | 3 | 60 | 2,490 |
| ref | 읽기 전용 참조의 복사와 저장 공간 공유 | 2 | 20 | 510 |
| selfadjoint | 상삼각 원소 수정과 전치 | 2 | 20 | 140 |
| array_reverse | 읽기 전용 행·열 뒤집기와 간격 | 2 | 30 | 2,930 |
| conservative_resize | 최대 크기가 정해진 행렬의 행·열 축소 | 5 | 30 | 5,130 |
| block | 뒤집은 행렬의 부분 영역 쓰기와 전치 읽기 | 3 | 30 | 2,980 |
| evaluators | 부분 영역 및 대각선 원소 쓰기 | 3 | 3 | 145 |
| blasutil | 한 칸씩 건너뛰는 데이터 읽기와 쓰기 | 2 | 20 | 7,620 |
| nullary | 등간격 수열의 첫 구간과 끝 구간 | 4 | 2 | 2,334 |
| basicstuff | 복소수 실수부, 불리언 비교, 배열 초기화 | 5 | 50 | 1,600 |
| jacobisvd | 임계값 복원과 행렬 계수 및 해 검증 | 2 | 30 | 942 |
| array_cwise | 정밀도, 수학 함수, 불리언 연산, 단일 원소 패킷 | 29 | 280 | 3,540 |
| packetmath_neon | NEON 41개와 일반 형 변환·복소수 연산 8개 | 49 | 520 | 520 |
| 합계 | | 114 | 1,145 | 32,441 |

#### 18차 결과 재확인

`7cb4d18`에서 실행한 32,431건은 모두 통과했습니다. 지정한 위치 중 두 곳은
gcov 기록을 별도로 검토했습니다. 아래 명령으로 해당 시험만 재확인할 수 있습니다.

```bash
bash functional_tests/run_batch.sh half_float blasutil
```

- `half_float`의 기존 초기값 검사는 통과했지만 `Half.h` 90행에 기본 생성자 실행 기록이
  없었습니다. 기존 검사를 유지하고 0xff로 채운 공간에 원시 객체를 직접 생성해
  0 비트가 되는지 10회 추가 검사합니다. 94행의 인자 있는 생성자는 별도 함수입니다.
- `blasutil`의 간격 2 저장 검사는 출력과 빈칸 보존을 모두 확인했습니다.
  `BlasUtil.h` 376행의 호출문을 우선 확인하고, 인라인 처리된 함수의 끝인 377행도
  대체 위치로 확인합니다. 최초 실행에서 377행 10회와 내부 저장문 317행 80회가
  기록됐습니다. 이 값은 해당 행의 실행 횟수로만 사용합니다.

`lu_preallocated`와 `packetmath_neon`은 각각 기존 LU 및 packetmath 시험 파일을
별도 옵션으로 빌드합니다. 이 두 그룹은 기존 장시간 시험을 실행하지 않습니다.
각 결과는 별도 폴더에 남으므로 기존 `packetmath`의 실패 40건도 그대로 남습니다.
나머지 13개는 해당 파일의 기존 검사까지 실행합니다. 누적 집계 시 13개의 이전 결과를
최신 결과로 교체하고 두 추가 그룹은 원본 파일별로 합산합니다.

마지막에 출력되는 `Batch 18 new target locations`와 시험별 표, 오류 요약만으로
우선 확인할 수 있습니다. `report/batches/batch_*/targets.tsv`에서 이번 114개 ID의
지정 위치와 실행 횟수를 조회할 수 있습니다. 지정 위치의 실행 횟수는 함수 진입 횟수와
다를 수 있습니다. 빌드 실패 등으로 확인할 수 없는 값은 미확인으로 남깁니다.
기존 결과와 합칠 때는 함수 ID로 중복을 제거합니다.

| 제외 또는 보류한 함수 ID | 사유 |
|---|---|
| EF00206 | const 복소수의 허수부를 읽는 구현에서 const를 제거하는 형 변환 검토 필요 |
| EF02321, EF03917, EF03918 | Sparse 모듈 또는 순회에 필요한 반복자 구현이 없음 |
| EF02383, EF02384, EF02388 | 해당 입력 조합에 맞는 원본 패킷 생성자 미확인 |
| EF02548 | 원본의 쓰기 가능한 목적지와 달리 읽기 전용 목적지 사용 |
| EF02877, EF02878 | 원소 접근을 차단하는 내부 구현 |
| EF03183, EF03186 | 직접 접근이 불가능한 블록의 읽기 전용 참조 입력식 검토 필요 |
| EF03625 | 현재 NEON 구성에 대응하는 16원소 복소수 패킷 없음 |

### 17차 일괄 시험

아래 표는 17차 당시의 결과입니다. 현재 브랜치에서 다음 명령을 사용하면
14개 파일에 반영된 18~20차 검사도 함께 실행되어 총 15,860회가 됩니다.

```bash
bash functional_tests/run_batch.sh --batch17
```

16차에서 실행이 확인되지 않은 함수 721개 중 118개를 대상으로 기존 원본 시험의
입력, 자료형, 호출 방식 또는 비교 항목을 확장했습니다. 추가한 82개 검사의
`#line`과 `cases.json`은 확장에 참고한 원본 검사 위치를 가리킵니다.
이번 실행에는 14개 파일의 기존 검사도 포함됩니다. 예상 비교는 기존 14,490회와
추가 766회를 합친 15,256회입니다. 16차의 packetmath는 이 묶음에 포함하지 않습니다.

| 시험 | 확장 내용 | 추가 검사 | 예상 비교 합계 | 확인할 함수 |
|---|---|---:|---:|---:|
| resize | 뷰의 크기 유지와 원소 수 | 3 | 12 | 3 |
| smallvectors | 읽기 전용 좌표와 단위 벡터 | 6 | 240 | 8 |
| miscmatrices | 행 또는 열을 유지한 상수 초기화 | 5 | 130 | 12 |
| diagonal | 대각선 위치와 읽기·쓰기 | 7 | 640 | 7 |
| diagonalmatrices | 동적 대각행렬의 초기화와 복사 | 7 | 560 | 13 |
| block | 저장 순서별 행·열과 고정 길이 구간 | 7 | 2,950 | 8 |
| nullary | 등간격 수열과 인덱스별 값 생성 | 3 | 2,332 | 3 |
| array_for_matrix | 원소별 비교와 최솟값·최댓값 | 7 | 1,020 | 5 |
| array_cwise | 배열과 행렬의 원소별 수학 연산 | 8 | 3,260 | 8 |
| triangular | 삼각행렬 원소 접근과 복사, 배율, 행렬식 | 11 | 730 | 21 |
| permutationmatrices | 인덱스 매핑과 행 교환, 역순열 | 9 | 762 | 17 |
| householder | 왼쪽·오른쪽 반사와 역변환 | 3 | 630 | 3 |
| qr_colpivoting | 임계값 설정과 복원, 전치 시스템 풀이 | 3 | 340 | 6 |
| cholesky | 분해 결과로 행렬 복원, 대각 원소 비교 | 3 | 1,650 | 4 |
| 합계 | | 82 | 15,256 | 118 |

추가한 제품 소스 확인 위치는 115곳입니다. MatrixCwiseUnaryOps.h의 29·32·40행은
MatrixBase와 ArrayBase에서 공유합니다. 두 클래스의 함수가 각각 호출됐는지는
gcov의 함수 이름과 진입 횟수를 대조한 후에 집계합니다. 이번 후보 수를 기존
커버리지에 미리 더하지 않습니다.

마지막에 출력되는 시험별 표와 오류 요약은 이번에 실행한 폴더에서만 읽습니다.
요약만으로 간접 호출까지 포함한 전체 함수 커버리지를 확정할 수 없습니다.
원본 제품과의 비교도 별도입니다. 고객 리포트의 형식과 판정은 유지합니다.

### 16차 일괄 시험

Yocto ARM64 환경에서 저장소 루트의 `bash functional_tests/run_batch.sh`를 실행하면 아래 표의 보강 시험 9개를 순차 실행합니다.
16차 당시 예상 비교는 113,818회였습니다. 이후 보강한 파일은 현재 설정으로 실행됩니다. 인수로 시험 이름을 지정하면 지정한 시험만 실행합니다.
실패한 시험이 있어도 나머지 시험을 진행하며, 결과 누락·빌드 오류·검사 실패·미확인 위치가 있으면 마지막에 종료 코드 1을 반환합니다.

- 각 시험의 고객용 엑셀과 JSON은 기존 결과 폴더에 유지합니다.
- 이번 명령에서 출력된 실행 폴더의 요약·설정·로그·관측값·gcov 기록만 모아 WSL 홈의 Eigen_coverage_batch_날짜_식별자.tar.gz로 저장합니다. 터미널에 해당 경로를 표시합니다. 이전 실행 결과는 포함하지 않습니다.
- 원본 검사 위치는 각 파일의 #line과 cases.json에 기록했습니다. 직접 이식한 검사와 입력 또는 비교 방법을 변경한 검사를 구분하기 위해 변경한 부분에 [VERIFICATION] 주석을 두었습니다.
- half_float, bfloat16_float의 비트 비교는 원본 상수값을 사용합니다. 원본이 출력만 하던 한계값은 numeric_limits와 비교하며 출력은 지역 스트림에서 확인합니다.
- adjoint와 product_extra는 원본의 무오류 실행 확인에 수치 검사를 추가했습니다. product_symm은 삭제된 곱셈 전에 좌변을 행렬로 복원해 비교합니다. cholesky와 qr_colpivoting은 크기 지정 생성자를 원본 복원 검사와 연결합니다.
- array_cwise의 16비트 연산은 스칼라 구현을 실수 기준값과 비교합니다. packetmath는 원본의 단일 원소 경로와 복소수 검사, NaN 전파 및 array_cwise.cpp 654·659행의 정수 시프트 비교를 패킷 단위로 적용합니다. 부호 없는 논리 시프트는 별도 검사입니다.
- logical_Packet4uc는 원본과 수정본 모두 부호 있는 오른쪽 이동 명령을 사용합니다. 상위 비트가 1인 바이트의 실제 결과와 부호 없는 기대값을 비교합니다. 실제 실패 여부와 원본과의 차이는 각각 실행 결과로 판단합니다.
- 지정 위치는 함수 전체 커버리지와 별도로 집계합니다. Transpose.h 65행은 두 오버로드가 공유하므로 함수 진입 기록을 함께 확인합니다.


WSL에서 Eigen 저장소 루트로 이동합니다. Bash, jq 1.6 이상, C++17을 지원하는 GCC, JSON 출력이 가능한 gcov, gzip과 `openpyxl`이 필요합니다. 기본 SDK 경로는 `/usr/local/tda4x_yocto_sdk_10.1.0/environment-setup-aarch64-oe-linux`입니다. ARM64 실행에는 `qemu-aarch64`가 필요합니다. SDK를 다른 위치에 설치했다면 실행 전에 해당 SDK 환경을 불러옵니다. 리포트에 사용할 Python은 필요에 따라 `REPORT_PYTHON`으로 지정합니다.

```bash
bash functional_tests/run_tests.sh determinant
bash functional_tests/run_tests.sh inverse
bash functional_tests/run_tests.sh all
```

시험 이름을 여러 개 넘기면 목록 전체를 확인한 뒤 지정한 순서대로 하나씩 실행합니다. 개별 시험이 실패해도 다음 시험을 진행합니다. 아래는 7c80c2b 이후 신규 18개와 기존 커버리지 미확인 3개를 재확인하는 예입니다. `inverse`는 기존에 수정한 집계 위치로 다시 확인합니다.

```bash
bash functional_tests/run_tests.sh \
  basicstuff miscmatrices integer_types dense_storage \
  initializer_list_construction diagonal_matrix_variadic_ctor \
  first_aligned dynalloc zerosized array_cwise array_for_matrix \
  triangular product_selfadjoint product_trmv product_trsolve \
  product_large numext special_numbers block inverse lu
```

위 21개 파일에서 105,134회 비교를 예상합니다. 그중 `numext`는 원본 내부의 100회 및 1,000회 반복을 포함해 90,260회입니다. 비교 횟수는 고유 시험 케이스 수와 다릅니다. 진행 도중 중단되면 위 목록에서 완료한 시험을 빼고 재실행할 수 있습니다.

현재 PC의 시험별 최신 실행 결과와 비교 진행률은 다른 WSL 터미널에서도 조회할 수 있습니다.

```bash
bash functional_tests/show_status.sh
watch -n 5 bash functional_tests/show_status.sh lu
```

`NO_LOG`는 이 PC에 해당 시험의 실행 기록이 없음을 뜻합니다. `NO_SUMMARY`는 최종 로그가 없고 실행 프로세스도 확인되지 않은 상태입니다. `INTERRUPTED`는 종료 코드 130 또는 143이 남은 실행을 뜻합니다. 진행률은 각 실행 폴더에 저장된 `cases.json`을 기준으로 계산합니다. 조회 명령은 생성된 파일을 읽기만 하므로 `watch`에서 `Ctrl+C`를 눌러도 다른 터미널의 시험은 계속 실행됩니다.

`all`은 표 순서대로 실행하며, 각 시험의 결과는 `report/<시험 이름>/run_*/`에 저장합니다. `summary.json`은 빌드·시험·커버리지 상태, `observations.csv`는 각 비교의 결과를 기록합니다. 수집한 로그를 바탕으로 고객 양식의 `SWUnitTestReport.xlsx`를 생성합니다. 함수 실행 여부는 제품 헤더의 gcov 기록으로 판단합니다. `block`의 반환문처럼 한 문장이 두 줄에 걸칠 때는 등록한 두 줄 중 실행 기록이 있는 한 줄만 사용합니다. 두 줄의 횟수를 더하지 않으며, 실제 집계한 줄 번호를 `summary.json`에 남깁니다. 일부 확인 위치에 실행 기록이 없어도 시험 판정과 커버리지 상태는 각각 확인할 수 있습니다.

## 15차 기능 시험 보강 (직전 시험 8f6edbe)

- 원본 develop 87c1acf의 test/basicstuff.cpp에서 basicStuffComplex의 행렬 검사(180~195행)를 추가했습니다. 346~347행의 동적 크기 MatrixXcf와 MatrixXcd를 사용합니다.
- 실수부와 허수부를 각각 대입하고 읽어 원본 행렬과 비교합니다. 실수부를 0으로 바꾼 후 원본 194~195행과 같이 실수부 전체가 0이고 허수부 전체가 0이 아닌지 확인합니다. 마지막 검사는 허수부의 모든 원소가 이전 값과 동일하다는 의미까지 포함하지 않습니다.
- 기존 7개 묶음의 난수 순서를 보존하기 위해 추가 검사는 별도 반복문에서 수행합니다. 원본의 행렬 생성 방식과 비교식은 유지합니다. 기존 1,430회에 2가지 자료형 × 6회 × 10회 반복을 더해 총 1,550회를 예상합니다.
- 복소수 행렬의 실수부와 허수부에 대입하기 위해 기존 data/upstream/Eigen/src/Core/CwiseUnaryView.h를 사용합니다. 이 보조 헤더는 집계에서 제외합니다. 제품의 CommonCwiseUnaryOps.h 2곳과 UnaryFunctors.h 3곳을 추가로 계측합니다.

## 14차 기능 시험 보강 (직전 시험 15add7b)

- 원본 develop 87c1acf의 test/array_cwise.cpp에서 667행, 692행, 694행의 입력 형식을 추가했습니다. 기존 9개 시험 묶음의 난수 순서를 유지하려고 기존 10회 반복을 모두 마친 뒤 추가 검사를 10회 반복합니다.
- 1×1 float 배열의 세제곱을 196행과 198행의 거듭제곱 식으로 확인합니다. 1×1 float와 4×4 double 배열에는 368~445행에서 선별한 검사 15개씩을 적용합니다. 반올림, 로그, 지수, 제곱근의 역수, 로지스틱 함수가 포함됩니다.
- 원본 349행의 select는 0 입력을 피하는 데 사용합니다. 원본 전역 함수는 비교식에 사용합니다. 이들 보조 헤더는 제품 함수 집계에서 제외합니다.
- 예상 비교는 기존 1,870회에 (2 + 15 + 15) × 10회를 더한 2,190회입니다. Core/functors/UnaryFunctors.h에서 실행 여부를 확인할 9개 위치를 추가했습니다. 위치별 실행과 이전 누계 대비 신규 함수 수는 gcov로 따로 확인합니다.

## 13차 기능 시험 보강 (직전 시험 1329ddd)

기준은 로컬 develop 87c1acf의 test/cholesky.cpp와 test/jacobi.cpp입니다. 두 시험 모두 시드 12345에서 기존 10회 반복을 먼저 마친 다음 추가 검사를 10회 반복합니다. 기존 시험에 공급되는 난수 순서를 보존합니다.

- cholesky는 원본 510~511행의 MatrixXcd 입력에서 2×2 크기를 선택했습니다. 289행에서 호출하는 공통 시험 중 61~78행의 행렬 생성과 282~283행의 LLT·LDLT 갱신을 사용합니다. 원본 49행과 52행에서 하삼각·상삼각 갱신 후 복원한 행렬을 직접 계산한 결과와 비교합니다.
- 복소수 갱신용 입력에만 대각 원소를 41씩 더했습니다. 실수부와 허수부가 각각 -1 이상 1 이하이므로 2차원 벡터의 제곱 노름은 최대 4입니다. 10회 차감해도 양의 정부호가 유지됩니다. 원본 조기 종료 조건과 비교식은 유지합니다. 예상 비교는 1,190회에 400회를 더한 1,590회입니다. JacobiRotation::makeGivens의 복소수 구현을 추가로 계측합니다.
- jacobi는 원본 63~75행의 행렬과 회전 계수 조합 9개를 모두 사용합니다. 기존 실수 3×3에 실수 4×4, 복소수 4×4 및 동적 크기의 실수·복소수 조합 8개를 추가했습니다. 각 조합에서 왼쪽 회전 후 두 행과 오른쪽 회전 후 두 열을 원본의 계산식으로 비교합니다. 예상 비교는 9 × 4 × 10으로 360회입니다. 이 시험의 신규 함수 수는 gcov 집계 후 확인합니다.

## 12차 기능 시험 보강 (직전 시험 f151768)

- 원본 develop 87c1acf의 test/jacobisvd.cpp 33행과 99~100행에서 정방 행렬에 적용하는 NoQRPreconditioner 경로를 사용합니다. test/svd_common.h 400행의 원소 0, 1, -1 조합 81개를 형식별로 한 번씩 검사합니다.
- full_complex_2x2는 Matrix2cd에서 영행렬의 특이값 또는 행렬 복원 결과, U와 V의 유니터리 성질을 243회 검사합니다. 원본 입력의 허수부는 모두 0입니다.
- least_squares_2x2는 Matrix2d에서 원본 svd_common.h 99~163행과 252행의 풀이를 사용합니다. 원본과 동일하게 잔차가 충분히 작으면 추가 검사를 생략합니다. 그 외에는 정규방정식과 해의 각 행을 미세하게 바꿨을 때 잔차가 줄어드는지 확인합니다. 단정밀도 전용 로그 단계 조정만 생략했습니다.
- 기존 372회에 복소수 243회와 최소제곱 예상 297회(특이행렬 33개 × 9회)를 더해 총 912회를 예상합니다. 최소제곱의 실제 비교 횟수는 난수로 만든 우변과 잔차 조건에 따라 달라질 수 있습니다. 건수가 다르면 seed와 observations.csv를 대조합니다.
- 실행 확인 위치는 복소수 블록 전처리, JacobiRotation::adjoint, SVDBase::setThreshold(value), 비상수 SVDBase::derived를 더해 20곳입니다. 신규 함수 수는 실행 후 gcov로 확인합니다.

## 11차 기능 시험 보강 (직전 시험 d83c2fb)

원본 jacobisvd.cpp 96~97행과 121행에서 호출하는 svd_common.h 검사를 추가했습니다. 대상은 수정 후 코드에 남아 있는 열 피벗 QR을 사용하는 JacobiSVD입니다.

| 입력 | 원본 검사 | 실행 횟수 | 예상 비교 |
|---|---|---:|---:|
| 기존 정사각 행렬 등 | 특이값, 행렬 복원, 직교성, 메모리 사전 할당 | 1 | 258 |
| 10×12 실수 행렬 | 초기화 전 접근 및 U 또는 V를 계산하지 않은 상태의 접근과 풀이 제한 | 1 | 17 |
| 7×5 복소수 행렬 | 같은 접근 조건을 행이 더 많은 경우에 확인 | 1 | 17 |
| 무한대 및 NaN을 포함한 실수 행렬 | 잘못된 입력 판정과 원본 결함 791 재현 입력 | 10 | 80 |

- 예상 합계는 372회입니다. 직사각 행렬은 원본과 같이 영행렬을 사용합니다. 해당 34회는 잘못된 접근을 차단하는지 확인하며 직사각 행렬의 수치 복원 정확도는 별도 검증 항목입니다.
- 추가 측정 위치는 세로형과 가로형에 대한 QR 준비 및 실행 4곳, QR 생성자와 SVD 결과 상태 조회 각 1곳입니다.
- 저장소 루트에서 SDK를 설정한 뒤 아래 명령을 실행합니다.

    bash functional_tests/run_tests.sh jacobisvd

## 10차 기능 시험 보강 (직전 시험 a397157)

| 시험 | 이전 비교 횟수 | 예상 비교 횟수 | 신규 측정 위치 | 원본에서 추가한 검사 |
|---|---:|---:|---:|---|
| linearstructure | 772 | 982 | 1 | 139행의 동적 float 배열에 21개 검사를 적용합니다. 70행에서 전체 배열과 블록의 원소별 곱을 대조합니다. |
| bfloat16_float | 1,190 | 2,210 | 3 | 122~133행의 100개 원소 변환 오차와 1 근처의 표현 정밀도 두 조건을 확인합니다. |

- linearstructure는 원본의 9번 하위 시험을 추가했습니다. 난수 소비 순서가 달라지므로 양쪽 제품을 비교할 때 같은 시험 코드와 시드를 사용합니다.
- bfloat16_float는 float 배열을 bfloat16으로 변환한 후 다시 float로 변환합니다. 원본의 VERIFY_LE 비교를 기존 VERIFY에 연결해 검사 위치와 판정을 기록합니다.
- SDK를 설정한 저장소 루트에서 다음 명령으로 두 시험만 실행합니다.

    bash functional_tests/run_tests.sh linearstructure bfloat16_float

## 9차 기능 시험 보강 (직전 시험 d28249b)

- 원본 `array_cwise.cpp` 349~454행에서 실수 배열 검사 38개를 추가했습니다. 기존 Array22f 입력에 적용하고, 스칼라 반올림은 원본 1×1 배열로도 확인합니다. 10회 반복 시 예상 비교 횟수는 1,480회에서 1,870회로 늘어납니다.
- 26개 배열 멤버 함수와 내부 반올림 함수 1개를 추가로 측정합니다. 원본과 같은 두 호출 방식의 결과를 비교하고 역삼각함수, 쌍곡함수, 지수 및 로그의 수학적 관계도 확인합니다.
- 원본의 배열 비교식을 유지하기 위해 data/upstream/Eigen/src/Core/GlobalFunctions.h에 필요한 원본 함수만 발췌했습니다. 이 파일은 array_cwise에서만 사용하고 제품 커버리지에서 제외합니다. 원본 Eigen이 해당 헤더를 이미 포함하면 중복으로 정의하지 않습니다.
- Yocto ARM64 기본 설정에서 C++11 수학 함수 사용을 전제로 합니다. SDK 설정 후 저장소 루트에서 아래 명령을 사용합니다.

    bash functional_tests/run_tests.sh array_cwise

## 8차 기능 시험 보강 (직전 시험 f3010a8)

7차 집계에서 실행 근거가 없었던 제품 함수 17개를 측정 목록에 추가했습니다. 실행 후 gcov 기록으로 확인합니다.

| 시험 | 7차 비교 횟수 | 8차 예상 비교 횟수 | 추가 측정 함수 | 검사 내용 |
|---|---:|---:|---:|---|
| half_float | 1,230 | 1,270 | 1 | 원본 28~40행의 half → uint16_t → half 변환 |
| bfloat16_float | 1,150 | 1,190 | 1 | 원본 52~64행의 bfloat16 → uint16_t → bfloat16 변환 |
| packetmath | 99,050 | 99,440 | 15 | 숫자 우선 최솟값·최댓값 6개, bfloat16 선택·절대차 2개, 수학 함수 7개 |

- 변환 전후에 1, 0.5, −0.33333, 0을 비교합니다. 각 자료형에서 원본 비교식 4개를 10회 반복합니다.
- `packetmath.cpp` 1030~1031행의 비교식을 Packet2f, Packet4f, Packet4bf에 적용합니다. 원본 난수 입력을 확인한 뒤 서로 다른 위치에서 왼쪽 또는 오른쪽 값만 NaN으로 바꿔 숫자 쪽을 선택하는지 확인합니다. 2개 비교식 × 3개 자료형 × 2개 입력 조건으로 반복당 12회입니다.
- Packet4bf에 원본 599행의 값 선택과 1033행의 절대차를 추가했습니다. 기존 실수 패킷의 수학 함수 검사 25회도 Packet4bf에 적용합니다. 전체 추가 비교는 (12 + 2 + 25) × 10 = 390회입니다.
- Yocto ARM64 NEON의 `__ARM_FEATURE_NUMERIC_MAXMIN` 및 Eigen 기본 `EIGEN_FAST_MATH` 설정을 전제로 합니다. 난수 사용 순서가 달라지므로 원본과 수정 후 결과를 비교할 때 양쪽 모두 동일한 8차 시험 코드와 시드를 사용합니다.

SDK를 설정한 저장소 루트에서 앞의 두 시험 결과를 확인한 후 긴 시험을 실행합니다.

```bash
bash functional_tests/run_tests.sh half_float bfloat16_float
bash functional_tests/run_tests.sh packetmath
```

## 7차 기능 시험 보강 (직전 시험 3165c4f)

5차에서 입력 조건을 검토한 함수 547곳 중 491곳을 아래 시험의 측정 목록에 추가했습니다.
6차와 중복될 수 있으며, 실제 증가량은 각 시험의 최신 정상 실행에서 나온 gcov 기록을 같은 함수 기준으로 합쳐 확인합니다.

| 시험 | 이전 비교 횟수 | 예상 비교 횟수 | 추가 측정 위치 | 원본에서 가져온 검사 |
|---|---:|---:|---:|---|
| diagonal_matrix_variadic_ctor | 48 | 60 | 2 | 서로 다른 자료형의 인수 3·4·5개로 생성한 float 대각행렬의 각 원소 |
| householder | 130 | 600 | 2 | 2×2 double, 4×4 float 반사 변환의 전치·켤레와 행렬 좌우 곱 |
| packetmath | 70,710 | 99,050 | 487 | 정수 패킷 16종, 2원소 float, 복소수 패킷 3종, bfloat16의 연산 및 메모리 접근 |
| 합계 | 70,888 | 99,710 | 491 | 비교 28,822회 추가 |

- 원본 `test/diagonal_matrix_variadic_ctor.cpp` 163~165행에서 각 생성자에 전달한 값과 실제 대각 원소를 비교합니다.
- 원본 `test/householder.cpp` 88~133행의 입력을 만들 때만 기존 support의 HouseholderQR을 사용합니다. 제품의 HouseholderSequence 전치와 켤레 함수를 측정합니다.
- 원본 `test/packetmath.cpp`에서 자료형별로 지원하는 연산을 선별했습니다. 정수 원소별 곱셈은 부호가 있으면 −9~9, 없으면 0~9로 제한합니다. 누적 곱셈은 한 원소만 2~9로 두고 나머지는 ±1 또는 1로 설정해 중간 계산도 표현 범위 안에 둡니다.
- NEON PacketMath.h 455곳과 Complex.h 32곳을 추가로 측정합니다. 특수한 NaN 처리 방식의 최솟값·최댓값 9곳, 원소가 하나인 복소수의 중복 읽기 2곳, 복소수 제곱근 3곳은 이번 측정 목록에서 제외했습니다. 나머지 42곳은 공통 패킷 구현 19곳과 기타 후보 23곳입니다.
- 기존 실행과 같은 시험 이름을 사용합니다. 6차 결과를 보관한 뒤 7차를 실행하고, 이전 결과와 새 결과의 비교 횟수를 중복 합산하지 않습니다.

저장소 루트에서 SDK 환경을 불러온 뒤 첫 두 시험의 결과를 확인하고 마지막 시험을 실행합니다.

```bash
bash functional_tests/run_tests.sh diagonal_matrix_variadic_ctor householder
bash functional_tests/run_tests.sh packetmath
```

## 6차 기능 시험 보강 (직전 시험 4d39a06)

5차 관리대장의 진입 0회 16개와 원본 참조 147개를 검토했습니다. 기존 시험 7개에 원본 검사 100곳을 추가했습니다. 아래 수량은 빌드 전 예상치입니다. 전체 실행 확인 함수 수는 원격 PC의 gcov 기록을 받은 뒤 중복을 제거하여 집계합니다.

| 시험 | 추가한 원본 검사 위치 수 | 기존 비교 | 변경 후 비교 | 추가 범위 |
|---|---:|---:|---:|---|
| half_float | 16 | 1,070 | 1,230 | 나머지와 삼각함수 |
| bfloat16_float | 12 | 1,030 | 1,150 | 삼각함수 |
| basicstuff | 3 | 1,370 | 1,430 | 복소수 실수부·허수부 읽기와 쓰기 |
| permutationmatrices | 22 | 2 | 672 | 3×3, 4×4 순열, 역순열, 행·열 교환, 제자리 대입 |
| array_cwise | 11 | 1,330 | 1,480 | 거듭제곱, 최소·최대, 절대차, 지수, 제곱근과 역수 |
| jacobisvd | 13 | 6 | 258 | 2×2 실수 81개 조합, 직교성, 3×3 대각행렬 재계산 |
| packetmath | 23 | 69,600 | 70,710 | NEON 원소 선택, 절대차, 부분합, 지수 분해·복원, 수학 함수 |
| 합계 | 100 | 74,408 | 76,930 | 기존 대비 2,522회 추가 |

기준 소스는 로컬 develop의 87c1acf3de33508ec7c9e5a061d93d1c6fbc573c입니다. 원본 시험 파일과 검사 행은 cases.json의 suites에 기록합니다. 100곳은 파일과 행의 조합을 중복 없이 센 값입니다. 5차까지의 718곳은 별도 선별 목록이므로 두 수를 더하지 않습니다.

- half_float와 bfloat16_float의 허용 오차는 원본 main.h의 NumTraits<T>::dummy_precision()을 사용합니다. 보고서에 기록할 때만 float로 변환합니다.
- permutationmatrices는 원본의 임시 객체 할당 횟수 검사를 제외하고 대입과 결과 비교를 유지합니다. 원소별 비교 9회와 16회를 포함해 67회씩 10회 반복합니다. bug890은 종전과 동일하게 한 번만 2회 비교합니다.
- array_cwise의 Select.h는 기존 입력 준비와 기준값 계산에만 사용합니다. 제품 함수로 집계하지 않습니다.
- jacobisvd.cpp의 100행과 142행에서 호출하는 svd_common.h의 검사를 가져왔습니다. 2×2의 각 원소를 0, 1, -1로 바꾼 81개 행렬을 사용합니다. 영행렬 1개와 나머지 80개는 각각 47행과 51행을 비교합니다. 53행과 54행은 각각 81회 검사합니다. 메모리 할당 제한 자체는 시험하지 않습니다.
- packetmath는 정수 뺄셈 및 부분합이 표현 범위를 넘지 않도록 입력값을 4로 나누었습니다. 원본 비교 매크로 두 개를 기존 data/upstream/test/packetmath_test_shared.h에 추가했습니다. Yocto ARM64 NEON 기본 EIGEN_FAST_MATH 설정 기준입니다. 추가 난수 사용으로 다음 반복의 입력 순서가 바뀔 수 있으므로 원본과 수정 후 결과 비교에는 같은 시험 소스와 시드를 사용합니다.

### 163개 후보 검토 결과

cases.json에 추가한 위치는 시험별로 93곳입니다. half와 bfloat16에서 공통으로 호출하는 sin, cos, tan 3곳과 기존에 실행된 Packet4f 선택 1곳을 구분하면 미확인 함수 89개가 남습니다. 5차 A 시트의 함수 ID를 기준으로 진입 0회 중 6개, 원본 참조 중 83개입니다. 지정 위치의 실행 여부와 전체 함수 커버리지는 따로 판정합니다.

| 이번 지정 위치에서 제외한 항목 | 수 | 판정 근거와 후속 검토 |
|---|---:|---|
| 진입 0회 중 나머지 | 10 | EF00020, EF00078, EF02182, EF02846, EF03212, EF03302, EF03355, EF03357, EF03454, EF03488. 해당 오버로드에 도달하는 원본 입력을 특정하지 못했습니다. |
| GenericPacketMath.h 및 numext::round | 18 | 기존 원본 참조 중 일반 구현 17개와 EF00223입니다. 현재 NEON 특수화, HasRound·HasBlend 등 활성 조건과 실제 자료형을 추가로 확인해야 합니다. |
| 16비트 패킷 수학 연산 | 11 | EF00471, EF00556, EF01398, EF01415, EF01669~EF01675. 16비트별 변환·오차·마스크 입력을 따로 검토해야 합니다. |
| 16비트 정밀도 및 하한값 | 4 | EF00491, EF00584는 시험 비교의 허용 오차로 사용합니다. EF00493, EF00586은 원본에서 출력만 합니다. 전용 기능 시험으로 계산하지 않습니다. |
| 배열 연산과 logistic | 29 | ArrayCwiseUnaryOps.h의 나머지 26개, EF02568, EF02093, EF02097. 원본의 대응 전역 함수가 없거나 참조가 입력 준비용이며, 패킷용 logistic은 별도 활성 조건 확인이 필요합니다. |
| 대칭행렬 곱 및 블록 크기 | 2 | EF03577의 원본 비교는 삭제된 대칭행렬 곱 구현에 의존합니다. EF03591은 원본에서 계산 결과를 판정하는 검사가 없습니다. |
| 합계 | 74 | 미확인 상태를 유지합니다. 새 gcov에서 간접 실행이 확인되면 반영합니다. |

### 원격 PC 실행 순서

저장소 루트에서 SDK 환경을 불러온 후 아래 두 묶음을 실행합니다. 첫 묶음은 6,220회, 두 번째는 70,710회입니다.

~~~bash
bash functional_tests/run_tests.sh half_float bfloat16_float basicstuff permutationmatrices array_cwise jacobisvd
bash functional_tests/run_tests.sh packetmath
~~~

## 4차 이후 실행 순서

1. 아래 12개 시험을 먼저 실행합니다. 원본 검사 718곳 중 아직 실행하지 않은 36곳이 대상입니다.
2. 다음 명령으로 `packetmath`를 별도 실행합니다. 기존 68,260회와 추가 1,340회를 합쳐 69,600회 비교할 예정입니다.

~~~bash
bash functional_tests/run_tests.sh packetmath
~~~

원본 `test/packetmath.cpp`의 64~189행 중 170행이 변환 결과와 원소별 기준값을 대조합니다. 조건부 보류 목록 C35의 이 한 곳을 134개 입력·출력 조합으로 확장했습니다. 기존 718곳 집계와 분리합니다. 원본과 동일한 입력 생성 도우미를 사용합니다. 고정 시드로 수정 후 제품과 원본을 각각 실행할 때 동일한 시험 코드를 사용합니다.

- NEON TypeCasting.h에서 4차까지 실행이 확인되지 않은 pcast 구현을 선별했습니다. 각 조합의 패킷 크기, 자료형, 변환 비율, 입력 인수 수, 메모리 읽기·쓰기 구현을 소스 기준으로 대조했습니다. 개별 비교 결과와 gcov 진입 기록을 확인하기 전에는 실행 함수 수에 포함하지 않습니다.
- 1→1은 28개, 1→2와 2→1은 각각 29개, 1→4와 4→1은 각각 18개, 1→8과 8→1은 각각 6개입니다. 이 숫자는 한 번의 변환에 사용하는 입력과 출력 패킷 개수입니다. 원본의 HasCast 조건을 유지하고 활성화되지 않은 조합에는 통과 기록을 만들지 않습니다.
- 4차 기준 미확인 함수 1,793개 중 함수 진입이 0회인 경우는 16개, 실행 기록 부족은 1,777개입니다. NEON 경로에 869개가 있으며 그중 134개가 이번 변환 후보입니다. 실행 이력과 정적 후보 수는 별도로 관리합니다.

## 후속 원본 검사 36곳 추가 (기준 커밋 f13a7f0)

4차 집계에서 원본 후보 718곳 중 679곳을 실행했습니다. 이번에 12개 시험에 36곳을 추가했습니다. 새 검사는 아직 빌드 및 실행 전입니다. 아래 횟수는 원본 조건문이 모두 참일 때의 예상치이며 시험 파일 수나 제품 함수 수와 구분합니다.

| 시험 | 원본 행 | 이전 비교 | 예상 비교 | 추가 내용 |
|---|---|---:|---:|---|
| linearstructure | 121, 123 | 770 | 772 | 아주 작은 실수로 나눈 두 결과, 반복 종료 후 한 번 검사 |
| array_for_matrix | 45, 46 | 930 | 950 | 열 합과 행 차이의 오차를 스칼라 기준으로 비교 |
| integer_types | 44, 45, 46 | 460 | 490 | 부호 있는 long 행렬의 부호 반전과 분배법칙 |
| nullary | 182, 188, 191 | 2,320 | 2,329 | 정수 수열을 역순으로 비교, 간격과 길이 변경 |
| basicstuff | 210 | 1,050 | 1,370 | float 및 int32_t 행렬을 double로 변환한 뒤 각 원소 비교 |
| block | 257, 263, 270, 272 | 1,440 | 2,880 | 두 저장 순서의 부분 행렬과 행·열 벡터 메모리 간격 |
| mapstride | 174 | 3,730 | 6,580 | 행 우선 4×4 입력의 음수 간격과 행 방향 반전 |
| array_cwise | 138, 147, 654, 656, 659, 661 | 1,270 | 1,330 | 0이 아닌 값으로 나눈 결과, 조건부 합 비교와 정수 비트 이동 |
| mixingtypes | 266, 270, 293 | 340 | 400 | 실수와 복소수 간 나눗셈 및 복합 대입 |
| cholesky | 202, 207, 225, 227, 241, 243 | 1,130 | 1,190 | 동적 4×4 LDLT의 제자리 풀이 결과와 제약·계수 부족 행렬 |
| product_small | 261, 269, 270, 281 | 390 | 394 | 벡터 외적, 1×1 역행렬, 고정 크기 행렬의 80제곱 |
| product_large | 87 | 80 | 81 | 동적 크기 행렬의 80제곱 |
| 합계 | 36곳 | 13,910 | 18,766 | 4,856회 증가 예상 |

SDK를 불러온 WSL 저장소 루트에서 순서대로 실행합니다. 마지막 두 시험은 긴 행렬 곱 식으로 인해 컴파일 자원 소모가 클 수 있습니다.

~~~bash
bash functional_tests/run_tests.sh linearstructure array_for_matrix integer_types nullary basicstuff block mapstride array_cwise mixingtypes cholesky product_small product_large
~~~

- 원본 검증식과 원본 행 번호를 유지했습니다. 입력은 두 제품에 동일하게 적용해야 합니다. 정수 계산은 표현 범위를 벗어나지 않도록 입력을 제한했습니다. block은 5×6 안의 2×3 영역, mapstride는 원본의 열 우선 입력에 행 우선 입력을 추가했습니다.
- basicstuff의 형 변환 입력은 원본 test/random_without_cast_overflow.h를 data/upstream/test에서 사용합니다. array_cwise의 Select.h는 0인 분모를 교체하는 입력 준비에 사용합니다. 이 헤더들과 공통 비교 코드는 제품 함수 집계에서 제외합니다.
- array_cwise 147행과 mixingtypes 266·270·293행의 원본 조건을 유지합니다. 조건이 성립하지 않으면 해당 기록이 없으므로 결과를 완료로 처리하지 않습니다. cholesky 202·207행은 풀이 결과만 판정합니다. 201·206행의 임시 객체 생성 횟수는 측정하지 않습니다.
- 제품 코드 실행 확인 위치에 ArrayBase::shiftLeft와 shiftRight를 추가했습니다. 실행 여부는 새 gcov 기록으로 확인합니다.

### 남은 3곳

| 원본 위치 | 보류 근거 |
|---|---|
| array_cwise.cpp 428 | 수정 후 제품에서 배열용 numext::real 특수화를 찾지 못했습니다. 지원 코드로 검증 대상 구현을 복원하지 않습니다. |
| block.cpp 147·149 | leftCols(c1)에서 c1열, topRows(r1)에서 r1행에 해당하는 선형 인덱스를 읽어 선택 영역을 벗어납니다. 원본 검증식은 변경하지 않았습니다. |

## 원본 검사 100곳 추가 (기준 커밋 efaf23f)

원본 검사 후보 718곳 중 앞선 단계에서 579곳을 추가했습니다. 이번에 100곳을 더 반영해 39곳이 남았습니다. 원본 검사 위치는 파일과 줄 번호로 구분합니다. 같은 위치에 여러 자료형이나 반복 입력을 적용하면 비교 횟수가 늘어납니다. 제품 함수 실행 여부는 gcov 결과로 별도 집계합니다.

| 시험 | 추가 위치 | 이전 비교 | 예상 비교 | 추가한 내용 |
|---|---:|---:|---:|---|
| basicstuff | 16 | 730 | 1,050 | 행·열 복사, 대입, 실수부와 동등 비교, noalias 복합 대입 |
| mapped_matrix | 5 | 800 | 1,080 | 정렬·비정렬 메모리의 행렬 및 벡터 뷰, Map·MapAligned 정적 메서드 |
| block | 7 | 660 | 1,440 | 고정·동적 2×5 블록과 중첩 블록을 행렬·벡터로 복사 |
| mixingtypes | 7 | 200 | 340 | 3×3·4×4 실수와 복소수의 대각행렬 곱, 내적·외적과 배열 연산 |
| product_syrk | 9 | 280 | 460 | 실수 행·열 벡터의 삼각 영역 누적, rank-1과 rank-k 갱신 및 보폭 적용 |
| product_extra | 56 | 150 | 467 | 복소수 행렬·벡터 곱, 크기 0인 곱, 결과를 입력에 다시 저장할 때의 크기 변경 |
| 합계 | 100 | 2,820 | 4,837 | 2,017회 증가 예정 |

직전 6개 시험이 끝난 후 코드를 갱신하고 SDK 환경을 불러온 뒤 저장소 루트에서 실행합니다.

```bash
bash functional_tests/run_tests.sh basicstuff mapped_matrix block mixingtypes product_syrk product_extra
```

- `block`은 기존 4×4 입력에 동적 5×8 입력을 추가합니다. 원본의 107·113행에 있는 2×5 블록을 시작 좌표 (3, 3)에서 읽으려면 최소 5행과 8열이 필요합니다.
- `mapped_matrix`는 원본 벡터 입력 6개와 정적 메서드 입력 5개를 사용합니다. 정렬을 끈 환경에서는 기존 행렬 검사와 마찬가지로 주소를 0으로 나누는 연산을 피합니다.
- `mixingtypes`의 163·167행은 같은 계산을 두 번 검사합니다. 원본처럼 줄 번호별로 기록합니다. 156·157행에서 필요한 행렬 × 대각행렬 연산은 제품에 구현이 없어 제외합니다.
- `product_extra`의 복소수 행렬은 원본 범위 중 행과 열을 각각 2~32로 한정합니다. 87·88행의 인덱스 생성을 위해 각 차원이 2 이상이어야 합니다. QEMU 실행 시간을 고려해 상한을 32로 정했습니다. 40~95행 및 115~125행에서 29곳을 추가했습니다. 음수 보폭을 다루는 97~111행은 이번 범위에서 제외했습니다.
- `product_extra`의 원본 373~380행은 반복 구간입니다. 기존 15곳과 신규 29곳을 10회씩 비교한 뒤 원본 382·383·388행의 세 회귀 시험에서 27곳을 한 번씩 비교합니다. 따라서 총 467회입니다. `cases.json`에서 해당 세 묶음만 `"once": true`로 표시합니다. 진행률과 결과 집계는 이를 동일하게 적용하며 고객 엑셀 양식은 유지합니다.

### 잔여 39곳의 검토 내용

| 원본 파일 | 위치 수 | 다음 검토 사항 |
|---|---:|---|
| array_cwise | 7 | 0으로 나누지 않도록 입력을 준비하는 select, 조건부 비교, 실수부 추출과 정수 시프트 |
| array_for_matrix | 2 | 행렬 표현식과 기준 스칼라 사이의 오차 비교 지원 |
| basicstuff | 1 | 자료형 변환 중 범위를 벗어나지 않게 입력을 생성하는 원본 보조 코드 |
| block | 6 | 147·149행의 부분 뷰 인덱스 범위와 257~272행의 무작위 블록 크기별 비교 수 |
| cholesky | 6 | 동적 크기 풀이 임시 객체 계측과 크기 3 이상에서의 특이행렬 검사 |
| integer_types | 3 | 부호 있는 정수 연산이 표현 범위를 벗어나지 않는 입력 조건 |
| linearstructure | 2 | 비정규화 실수 연산과 원본의 단일 실행 조건 |
| mapstride | 1 | 원본 호출 중 행 우선 행렬이 174행에 도달할 수 있는지 확인 |
| mixingtypes | 3 | 분모의 최솟값에 따라 비교를 건너뛰는 경우의 집계 방식 |
| nullary | 3 | 정수 범위와 간격에 따른 등간격 수열 및 반복 횟수 |
| product_large | 1 | 행렬을 연속해서 곱하는 긴 식의 빌드 자원과 원본 단일 실행 조건 |
| product_small | 4 | 1×1 역행렬과 벡터의 곱 및 긴 행렬 곱의 빌드 자원 |

아래 단계별 비교 횟수는 해당 시점의 설정 기준입니다.

## 원본 검사 80곳 추가 (기준 커밋 1355d9c)

직전 실행에서 수정 후 제품 3,711개 함수 중 1,902개(51.25%)의 실행을 확인했습니다. 이번에는 남아 있던 원본 검사 후보 219곳 중 80곳을 기존 시험 파일 6개에 추가했습니다. 남은 139곳은 적용 가능성을 추가로 검토해야 합니다. 아래 예상 횟수에는 반복과 자료형별 비교가 포함됩니다. 신규 함수 수는 실행 후 gcov 기록으로 집계합니다.

| 시험 | 원본 추가 위치 | 직전 비교 | 예상 비교 | 추가한 내용 |
|---|---:|---:|---:|---|
| initializer_list_construction | 24 | 202 | 368 | 고정 행 벡터, 한쪽 크기가 동적인 행렬·배열, 5×4 배열과 동적 열 벡터 생성 |
| integer_types | 11 | 240 | 460 | 부호 없는 정수의 대입, 실수부, 복합 대입, 행렬 곱의 분배·결합 법칙 |
| linearstructure | 7 | 630 | 770 | 실수와 복소수 행렬의 곱셈·나눗셈 및 배열 덧셈·뺄셈 |
| product_small | 7 | 230 | 390 | 행·열 블록 곱과 3행·5행 행렬의 lazyProduct |
| nullary | 6 | 2,116 | 2,320 | 양 끝값이 같은 수열, 고정 배열 일부, 정수 60,000개 및 Ref 계산 결과 |
| array_cwise | 25 | 860 | 1,270 | 배열 생성 인수, 원소별 역수, 복소수 부호와 제자리 전치 |
| 합계 | 80 | 4,278 | 5,578 | 1,300회 증가 예정 |

SDK 환경을 불러온 뒤 저장소 루트에서 다음 명령을 한 번 실행합니다.

```bash
bash functional_tests/run_tests.sh initializer_list_construction integer_types linearstructure product_small nullary array_cwise
```

- `integer_types`는 원본 14~15행의 정수 동등 비교를 그대로 사용합니다. 부호 있는 정수의 오버플로 가능성이 있는 연산은 이번 범위에서 제외했습니다.
- `linearstructure`는 결과값을 비교합니다. 별도 계측 코드가 필요한 원본의 `g_called` 최적화 검사는 제외했습니다.
- `nullary`는 기존 동적 벡터 입력 100회에 원본 176·178행을 추가하고 255·267·295·301행을 한 번씩 검사합니다. 내부 형식의 컴파일 검사와 동적 정수 벡터의 추가 반복은 포함하지 않습니다.
- 제품 확인 위치 6곳을 추가했습니다. 기존 실행 결과와 비교할 때는 시험별 최신 결과만 반영합니다. 아래 이전 단계별 표의 비교 횟수는 당시 설정 기준입니다.

## 후속 기능시험 5개와 집계 위치 수정 1개 (기준 커밋 1f877c1)

직전 결과에서 남은 원본 후보 289곳 중 70곳을 선별했습니다. 같은 원본 줄을 자료형이나 크기를 바꿔 여러 번 실행해도 한 곳으로 셉니다. 나머지 219곳은 적용 여부를 검토해야 합니다. 이번에 등록한 제품 코드 확인 위치 13곳은 다음 실행에서 gcov로 확인합니다.

| 시험 | 추가 검사 | 원본 추가 위치 | 직전 비교 | 예상 비교 |
|---|---|---:|---:|---:|
| diagonal_matrix_variadic_ctor | 원소가 없는 고정·동적 대각행렬 생성 | 8 | 40 | 48 |
| zerosized | 빈 행렬과 블록의 연산, 곱의 크기와 값 | 9 | 29 | 116 |
| initializer_list_construction | 정수 입력 해석, 길이 4·5의 행·열 벡터와 배열 생성 | 20 | 114 | 202 |
| evaluators | 고정·동적 크기 행렬 곱의 결과 비교 | 18 | 124 | 142 |
| triangular | SelfAdjointView::triangularView 실행 확인 위치만 변경 | 0 | 620 | 620 |
| numext | 복소수 위상, 실수·복소수 제곱근 및 역제곱근 | 15 | 8,060 | 90,260 |
| 합계 | | 70 | 8,987 | 91,388 |

SDK 환경을 불러온 뒤 먼저 5개 시험에서 1,128회 비교를 확인합니다. 반복이 많은 `numext`는 별도로 실행할 수 있습니다.

```bash
bash functional_tests/run_tests.sh diagonal_matrix_variadic_ctor zerosized initializer_list_construction evaluators triangular
bash functional_tests/run_tests.sh numext
```

- `triangular`의 기존 실행 `run_ODvoXUh6`은 620회 모두 통과했습니다. gcov에서 같은 반환문의 174행은 40회 실행됐고 172행에는 기록이 없어 다음 실행부터 174행을 사용합니다. 기존 summary.json은 그대로 둡니다.
- `diagonal_matrix_variadic_ctor`의 원본 97·98행과 151·152행은 각각 행 수를 두 번 확인합니다. 열 수 검사로 바꾸지 않고 별도 항목으로 기록합니다.
- `zerosized`는 MatrixXf에서 빈 행렬 2개와 빈 블록 4개에 공통 검사 13개를 적용합니다. 여기에 행렬 크기·곱 등 독립 검사 9개를 더해 87회가 추가됩니다.
- `numext`는 원본의 외부 반복 10회와 내부 반복을 유지합니다. 반복 한 번에 기존 절댓값 806회, 복소수 위상 관련 204회, 제곱근과 역제곱근 각 4,008회입니다. 복소수의 특수값 표를 비교하는 원본 144·230행은 이번 대상에 포함하지 않습니다.

## 후속 기능시험 22개 (기준 커밋 bd91e13)

원본에서 추가 검토한 718곳 중 429곳을 기존 시험에 반영했습니다. 같은 원본 파일의 같은 줄은 여러 입력으로 실행해도 한 곳으로 셉니다. 나머지 289곳은 이번 실행 범위에서 제외했으며 후속 검토 대상으로 남겨 둡니다. 제품 확인 위치 58곳은 gcov로 실행을 확인할 코드 줄입니다. 실제 신규 실행 함수 수는 실행 후 전체 함수 목록과 대조해 산정합니다.

| 순서 | 시험 | 보강한 내용 | 추가 원본 위치 | 추가 제품 확인 위치 | 이전 비교 | 예상 비교 |
|---:|---|---|---:|---:|---:|---:|
| 1 | half_float | 실수 변환, 무한대·NaN과 최솟값 | 33 | 7 | 740 | 1,070 |
| 1 | bfloat16_float | 부호 있는 0, 실수 변환과 표현 한계 | 37 | 7 | 660 | 1,030 |
| 1 | commainitializer | 고정·동적 블록 조합과 열이 없는 블록 | 7 | 1 | 3 | 16 |
| 1 | basicstuff | 고정 크기 행렬·배열의 포인터 및 값 초기화 | 31 | 2 | 220 | 730 |
| 1 | block | 행·열 선택, 최솟값·최댓값과 빈 블록 크기 | 16 | 3 | 500 | 660 |
| 1 | ref | 참조를 통한 원본 행렬·벡터 변경 | 13 | 0 | 340 | 490 |
| 1 | redux | 벡터의 앞·뒤·중간 및 빈 구간 집계 | 15 | 0 | 300 | 650 |
| 1 | vectorwiseop | 행·열별 덧셈과 뺄셈, 빈 행렬 집계 | 23 | 0 | 119 | 142 |
| 1 | array_cwise | 배열 초기화, 수치 집계와 NaN 처리 | 34 | 4 | 500 | 860 |
| 1 | array_for_matrix | 배열·행렬 간 참조, 비교 결과와 크기 변경 | 45 | 6 | 480 | 930 |
| 2 | adjoint | 내적, 부분 행렬 전치 및 복원 | 6 | 0 | 480 | 540 |
| 2 | array_reverse | 열 교환과 행별 역순 비교 | 2 | 0 | 2,880 | 2,900 |
| 2 | mapstride | 메모리 간격과 음수 간격을 적용한 역순 읽기 | 24 | 2 | 880 | 3,730 |
| 2 | diagonalmatrices | 왼쪽 대각행렬 곱, 합·차와 스칼라 곱 | 13 | 4 | 360 | 490 |
| 2 | product_extra | 곱의 내부 차원이 0일 때 계산 결과 | 14 | 0 | 10 | 150 |
| 2 | product_large | 곱셈 후 크기 변경, 행과 전치행렬의 곱 | 3 | 0 | 50 | 80 |
| 2 | geo_homogeneous | 3차원 동차좌표 정규화와 행렬 곱 | 8 | 3 | 320 | 400 |
| 2 | householder | 반사 변환 전후의 길이와 나머지 성분 | 8 | 0 | 50 | 130 |
| 2 | triangular | 삼각행렬 풀이, 직사각형 영역 및 교환 | 48 | 5 | 140 | 620 |
| 2 | cholesky | LLT·LDLT 전치 관계와 초기화 전 접근 | 24 | 2 | 890 | 1,130 |
| 2 | qr_colpivoting | 직교성, 열 순열 복원과 역행렬 풀이 | 4 | 3 | 240 | 280 |
| 3 | packetmath | NEON 반올림 경계값, 제곱근의 역수와 NaN 집계 | 21 | 9 | 16,680 | 68,260 |
| 합계 | 22개 | | 429 | 58 | 26,842 | 85,288 |

ARM64용 GCC와 QEMU를 기준으로 계산한 예상 횟수입니다. 이전에 완료한 시험 중 변경된 22개만 실행합니다. 아래 명령을 같은 WSL 터미널에서 순서대로 실행합니다.

```bash
cd ~/eigen-oss-verification &&
source /usr/local/tda4x_yocto_sdk_10.1.0/environment-setup-aarch64-oe-linux &&
bash functional_tests/run_tests.sh half_float bfloat16_float commainitializer basicstuff block ref redux vectorwiseop array_cwise array_for_matrix

bash functional_tests/run_tests.sh adjoint array_reverse mapstride diagonalmatrices product_extra product_large geo_homogeneous householder triangular cholesky qr_colpivoting

bash functional_tests/run_tests.sh packetmath
```

- 처음 두 묶음은 총 17,028회입니다. 세 번째 묶음은 68,260회입니다. `packetmath`에서는 실수 변환 경계값을 float 581개, double 1,125개로 구성합니다. 올림·내림·가장 가까운 정수 변환을 10회씩 반복해 이 부분에서만 51,180회 비교합니다. 원본의 정확 비교 도우미는 `data/upstream/test/packetmath_test_shared.h`에 두었습니다.
- `mapstride`는 원본 243행의 열 우선 Matrix4d 입력을 사용합니다. 175행을 집계하며 행 우선 입력용 174행은 집계하지 않습니다. `array_reverse`는 열 교환 결과를 확인합니다. ARM64에서 AVX 동작은 확인할 수 없습니다.
- `diagonalmatrices`는 제품에 남은 왼쪽 대각행렬 곱을 사용합니다. 오른쪽 대각행렬 곱과 `geo_homogeneous`의 Transform 연산은 제외했습니다. `cholesky`의 초기화 전 접근 검사는 원본이 요구한 오류가 발생하면 통과합니다.
- `bash functional_tests/show_status.sh`에서 새 실행 폴더, 비교 횟수 및 리포트 상태를 확인합니다. 이전 실행이 표시되는 경우 해당 폴더의 `cases.json`과 현재 설정을 대조합니다. 원본과 수정 후 제품의 동등성은 같은 시험 코드와 시드로 양쪽을 실행한 후 비교합니다.

## 이전 원본 검사 200곳 추가 이력 (3a3db74 → bd91e13)

기존 시험 14개에 원본 검사 200곳을 추가했습니다. 아래 수치는 ARM64에서 실행할 때의 예상값입니다. 아래 명령은 bd91e13 당시의 기록입니다.

| 차수 | 파일 수 | 추가한 원본 검사 위치 | 추가한 제품 확인 위치 | 이전 비교 | 예상 비교 |
|---|---:|---:|---:|---:|---:|
| 1차 | 3 | 102 | 34 | 713 | 1,519 |
| 2차 | 5 | 45 | 10 | 2,506 | 4,036 |
| 3차 | 6 | 53 | 6 | 19,300 | 19,960 |
| 합계 | 14 | 200 | 50 | 22,519 | 25,515 |

원격 PC의 WSL에서 변경 사항을 받은 뒤 아래 명령을 순서대로 실행합니다. 각 명령은 저장소 루트에서 같은 터미널을 사용합니다. 특정 시험이 실패하면 해당 시험의 결과 폴더에서 `build.log`, `run.log`, `report.log`, `summary.json`을 확인합니다.

```bash
cd ~/eigen-oss-verification &&
source /usr/local/tda4x_yocto_sdk_10.1.0/environment-setup-aarch64-oe-linux &&
bash functional_tests/run_tests.sh half_float bfloat16_float vectorwiseop

bash functional_tests/run_tests.sh array_cwise adjoint nullary cholesky product_large

bash functional_tests/run_tests.sh ref visitor array_for_matrix prec_inverse_4x4 product_trsolve packetmath
```

- 원본 `test/*.cpp`의 파일과 줄 번호로 위치를 구분합니다. `packetmath`의 9곳은 float와 double에 각각 적용합니다. `vectorwiseop`의 행·열 집계 8곳은 각 8번, `product_trsolve`의 4곳은 각 2번 비교합니다.
- `nullary`는 기존 동적 벡터 100개에 대해 원본 177행에서 크기를 복원한 뒤 203행을 10회, 209행을 1회씩 확인합니다. `array_for_matrix`는 길이 0에서 노름 4종만 확인합니다.
- `cholesky`의 오류 입력 5종은 원본의 단독 호출을 공통 실행기에 맞춰 10회 반복합니다. `product_large`의 캐시 설정과 `prec_inverse_4x4`의 독립 블록 검사도 각 10회입니다. 캐시 값은 매회 복구합니다. 삭제된 FullPivLU에 의존하는 반복문은 제외했습니다.
- 추가한 제품 확인 위치 50곳은 실행 여부를 확인할 후보입니다. 전체 함수 커버리지 계산에는 시험별 최신 유효 gcov 기록에서 동일한 함수의 중복을 제거해야 합니다. 같은 시험의 이전 결과와 새 결과를 합산하지 않습니다.

## 이전 13개 시험 보강 이력 (a741084 → 3a3db74)

다음 수치와 명령은 3a3db74 당시의 기록입니다. 선별한 17개 묶음의 원본 검사 위치는 총 110곳입니다. 이 중 106곳은 검사 코드를 추가했고 4곳은 기존 코드의 입력을 추가했습니다. 비교 횟수는 21,386회에서 24,246회로 증가했습니다.

```bash
bash functional_tests/run_tests.sh cholesky
bash functional_tests/run_tests.sh array_cwise nullary geo_homogeneous miscmatrices \
  inplace_decomposition product_trsolve householder product_small array_reverse mapstride
bash functional_tests/run_tests.sh qr_colpivoting
bash functional_tests/run_tests.sh packetmath
```

원본 대조 시 두 버전에 동일한 시험 코드·입력·시드·실행 환경을 사용합니다. 아래 조건은 현재 이식한 범위에만 적용합니다.

- `cholesky`는 원본처럼 LDLT 검사 후 부호를 되돌립니다. 갱신 시험에만 대각 원소에 21을 더합니다. 2차원 벡터의 각 원소와 계수의 절댓값은 1 이하이므로 10회 차감 시 최대 감소량은 20입니다. 양의 정부호가 유지되도록 입력을 설정해 상·하삼각의 갱신 결과를 모두 기록합니다. 원본의 조기 종료 조건은 유지합니다.
- `miscmatrices`는 4×4에서 두 인덱스가 같으면 두 번째 인덱스를 다음 행으로 옮깁니다. `inplace_decomposition`은 4×3 입력으로 원본의 직사각형 분기를 확인합니다.
- `nullary`의 동적 벡터는 길이 2~30,000으로 100회 검사합니다. 같은 함수 내부에서 길이 0과 1을 별도 확인합니다. `product_small`의 bool 행렬 B는 5×4로 고정하고 원소와 A의 행 수는 무작위로 생성합니다.
- `product_trsolve`의 동적 입력은 원본 88~99행의 빈 행렬 분기만 추가했습니다. `qr_colpivoting`의 초기화 전 접근 및 `array_reverse`의 벡터 회귀 검사는 원본에서 한 번 호출되며 여기서는 기존 실행기의 반복 단위에 맞추어 10회 호출합니다.
- `qr_colpivoting`의 초기화 전 접근은 예외 검출을 위한 검사입니다. 해당 함수의 정상 결과까지 확인했다는 의미는 아닙니다. 실제 실행 여부는 새 실행 폴더의 `summary.json`과 gcov 자료를 대조합니다. 기존 실행 결과와 중복 합산하지 않습니다.

## 4단계 추가 시험

기존 55개 시험의 실행 폴더를 유지한 채 아래 16개만 순서대로 실행합니다. 원본 검사를 선별한 범위는 아래 표에 기재했습니다. 예상 기록 15,333건에는 `mapstaticmethods` 보완 검사 17건이 포함됩니다. 반복 비교 횟수와 고유 시험 수는 다릅니다. `blasutil`은 7×8 행렬에서 패킷별로 모든 원소를 비교한 뒤 결과 1건을 기록합니다. `product_notemporary`는 수치 결과만 확인하며 임시 객체 개수는 확인하지 않습니다.

```bash
bash functional_tests/run_tests.sh \
  mapstaticmethods blasutil symbolic_index rvalue_types rand \
  array_of_string fastmath meta nesting_ops sizeof mixingtypes product_symm

bash functional_tests/run_tests.sh \
  product_mmtr product_syrk product_trmm product_notemporary
```

두 번째 묶음은 큰 행렬 연산이 반복되어 시간이 오래 걸릴 수 있습니다. 중단되면 `bash functional_tests/show_status.sh`로 확인 후 완료하지 않은 이름만 지정합니다.

`type_alias.cpp`는 정적 타입 검사만 수행합니다. SDK를 불러온 뒤 별도로 컴파일 검사하고 종료 상태를 확인합니다. 실행 목록, 비교 건수, gcov 및 고객 리포트에 포함하지 않습니다.

```bash
read -r -a sdk_cxx <<< "$CXX"
"${sdk_cxx[@]}" -std=c++17 -I . -fsyntax-only functional_tests/test_type_alias_modi.cpp &&
  echo 'type_alias compile PASS'
```

`io.cpp`의 주 검증 대상인 출력 기능은 제품에서 삭제되어 보류했습니다. 해당 기능을 지원 코드로 대체하지 않습니다. `mapstaticmethods`의 보완 검사는 연속 영역의 최종 상태만 판정합니다. 개별 오버로드는 실행 기록을 확인하며 각 오버로드의 산출값까지 독립적으로 검증하지 않습니다.

## 적용 범위

| 실행 이름 | 원본 `test/` 파일 | 브랜치의 실행 파일 | 반영 범위 |
|---|---|---|---|
| `determinant` | `determinant.cpp` | `test_determinant_modi.cpp` | 원본 전체 검사와 가변 크기 입력 |
| `inverse` | `inverse.cpp` | `test_inverse_modi.cpp` | 원본 전체 검사 |
| `lu` | `lu.cpp` | `test_lu_modi.cpp` | 부분 피벗 LU의 분해·복원·풀이·조건수·초기화 검사 |
| `inplace_decomposition` | `inplace_decomposition.cpp` | `test_inplace_decomposition_modi.cpp` | 부분 피벗 LU의 제자리 분해, 4×3 열 피벗 QR 제자리 분해 및 최소제곱 풀이 |
| `prec_inverse_4x4` | `prec_inverse_4x4.cpp` | `test_prec_inverse_4x4_modi.cpp` | 원본 4×4 순열행렬 검사, 5×5 행렬의 4×4 블록 역행렬 |
| `product_small` | `product_small.cpp` | `test_product_small_modi.cpp` | 고정·동적 벡터 곱, 동적 bool 행렬 누적 곱, 블록 곱 및 lazyProduct |
| `cholesky` | `cholesky.cpp` | `test_cholesky_modi.cpp` | LLT·LDLT 복원·풀이·갱신 및 오류 입력, 메모리를 미리 할당한 10×10 LLT의 복원 1,620회 |
| `geo_homogeneous` | `geo_homogeneous.cpp` | `test_geo_homogeneous_modi.cpp` | 3차원·8차원 동차좌표 변환, 정규화 및 좌우 행렬 곱 |
| `householder` | `householder.cpp` | `test_householder_modi.cpp` | 실수 2×2·4×4 반사 변환, 길이 보존 및 연속 변환의 전치·켤레·좌우 곱 비교 |
| `jacobi` | `jacobi.cpp` | `test_jacobi_modi.cpp` | 고정·동적 실수 및 복소수 행렬의 좌우 회전 9개 조합 |
| `qr_colpivoting` | `qr_colpivoting.cpp` | `test_qr_colpivoting_modi.cpp` | 열 피벗 QR 행렬식·랭크·영공간·가역성, 초기화와 10×20 행렬의 복원 310회 |
| `jacobisvd` | `jacobisvd.cpp` | `test_jacobisvd_modi.cpp` | 3×3 풀이, 실수·복소수 2×2 복원과 직교성, 실수 최소제곱 풀이, 사전 할당 후 재계산, 직사각 행렬의 접근 제한, 무한대 및 NaN 판정 |
| `corners` | `corners.cpp` | `test_corners_modi.cpp` | 원본 전체 검사. 가변·고정 크기와 const·비const 코너 및 행·열 블록 |
| `resize` | `resize.cpp` | `test_resize_modi.cpp` | 원본 전체 검사. 행렬과 행·열 벡터의 resizeLike 및 크기 확인 |
| `array_replicate` | `array_replicate.cpp` | `test_array_replicate_modi.cpp` | 원본 전체 검사. 가변·고정 반복과 행별·열별 반복 |
| `diagonal` | `diagonal.cpp` | `test_diagonal_modi.cpp` | 크기가 정해진 입력의 주 대각선, 위·아래 대각선과 빈 대각선 검사 |
| `array_reverse` | `array_reverse.cpp` | `test_array_reverse_modi.cpp` | 고정 크기 행렬 반전, 제자리 반전, 역순 대입, 4원소 벡터 역순 확인 |
| `constructor` | `constructor.cpp` | `test_constructor_modi.cpp` | 원본의 스칼라 초기화와 가변 크기 생성자 검사 |
| `commainitializer` | `commainitializer.cpp` | `test_commainitializer_modi.cpp` | 원본 3×3 정상 입력 검사. 스칼라와 열 벡터 및 행 표현식 입력 |
| `swap` | `swap.cpp` | `test_swap_modi.cpp` | 원본 고정·가변 크기의 정상 교환, 저장 순서가 다른 행렬 및 블록·전치 표현식 |
| `adjoint` | `adjoint.cpp` | `test_adjoint_modi.cpp` | 전치·켤레전치, 내적·정규화 및 복소수 전치식에 대입한 결과 600회 |
| `conservative_resize` | `conservative_resize.cpp` | `test_conservative_resize_modi.cpp` | 가변 행렬과 행벡터의 크기 변경 전후 데이터 보존 |
| `mapped_matrix` | `mapped_matrix.cpp` | `test_mapped_matrix_modi.cpp` | 정렬·비정렬 메모리의 행렬 및 벡터 뷰, Map·MapAligned 정적 메서드 |
| `mapstride` | `mapstride.cpp` | `test_mapstride_modi.cpp` | 고정·가변 간격의 벡터 Map과 행렬 저장 순서별 간격 비교(결함 1453) |
| `ref` | `ref.cpp` | `test_ref_modi.cpp` | Ref로 원본 행렬과 블록 참조 및 변경 전파, 고정 크기 행·열 참조 및 전치 |
| `redux` | `redux.cpp` | `test_redux_modi.cpp` | 합·평균·곱·최솟값·최댓값과 빈 블록의 집계 |
| `product_extra` | `product_extra.cpp` | `test_product_extra_modi.cpp` | 행렬 곱 회귀 검사, 차원 중 하나 이상이 0인 행렬의 분할 크기 488회 |
| `nullary` | `nullary.cpp` | `test_nullary_modi.cpp` | 단위·상수행렬, 등간격 수열과 경계값, 정수 수열, Ref 및 setUnit |
| `visitor` | `visitor.cpp` | `test_visitor_modi.cpp` | 최솟값·최댓값과 위치, NaN 전파 옵션, 벡터 동률과 NaN 처리 |
| `linearstructure` | `linearstructure.cpp` | `test_linearstructure_modi.cpp` | 행렬·벡터 연산과 복합 대입, 실수와 복소수 행렬의 혼합 연산 |
| `selfadjoint` | `selfadjoint.cpp` | `test_selfadjoint_modi.cpp` | 상·하삼각 뷰에서 대칭 행렬 생성과 더하기·빼기 |
| `permutationmatrices` | `permutationmatrices.cpp` | `test_permutationmatrices_modi.cpp` | 순열 곱, 역순열, 행·열 교환과 Map 회귀 시험 |
| `diagonalmatrices` | `diagonalmatrices.cpp` | `test_diagonalmatrices_modi.cpp` | 대각 표현식 변환·대입, 대각행렬이 왼쪽인 곱 |
| `smallvectors` | `smallvectors.cpp` | `test_smallvectors_modi.cpp` | 2·3·4요소 벡터의 생성과 x·y·z·w 접근 |
| `vectorwiseop` | `vectorwiseop.cpp` | `test_vectorwiseop_modi.cpp` | 행·열 단위 벡터 대입, 덧셈, 뺄셈, 곱셈·나눗셈, 논리 집계와 정규화 |
| `block` | `block.cpp` | `test_block_modi.cpp` | 고정·동적 2×5 블록과 중첩 블록을 행렬·벡터로 복사 |
| `is_same_dense` | `is_same_dense.cpp` | `test_is_same_dense_modi.cpp` | 행렬·블록·Ref가 같은 메모리 구간을 참조하는지 확인 |
| `basicstuff` | `basicstuff.cpp` | `test_basicstuff_modi.cpp` | 행·열 복사, 대입, 복소수 스칼라 및 행렬의 실수부·허수부 읽기와 쓰기, 동등 비교, noalias 복합 대입 |
| `miscmatrices` | `miscmatrices.cpp` | `test_miscmatrices_modi.cpp` | 1×1 대각 원소와 4×4 비대각 원소, 단위행렬 생성 |
| `product_selfadjoint` | `product_selfadjoint.cpp` | `test_product_selfadjoint_modi.cpp` | 대칭행렬의 상·하삼각 영역과 부분 블록 갱신 |
| `product_trmv` | `product_trmv.cpp` | `test_product_trmv_modi.cpp` | 삼각행렬과 벡터의 좌우 곱, 전치 및 켤레 |
| `product_trsolve` | `product_trsolve.cpp` | `test_product_trsolve_modi.cpp` | 4×4 삼각행렬의 좌우 풀이, 0×0 동적 삼각행렬의 solve 및 solveInPlace, 열 뷰 및 간격 2의 Map |
| `triangular` | `triangular.cpp` | `test_triangular_modi.cpp` | 삼각행렬 판별, 덧셈과 대입 |
| `special_numbers` | `special_numbers.cpp` | `test_special_numbers_modi.cpp` | 일반 값·NaN·무한대 구분, 원본의 10 × g_repeat 적용 |
| `zerosized` | `zerosized.cpp` | `test_zerosized_modi.cpp` | 빈 행렬·벡터·블록의 합·곱·노름·크기, 최솟값·최댓값 조회 오류 및 빈 블록 곱 |
| `dense_storage` | `dense_storage.cpp` | `test_dense_storage_modi.cpp` | 고정·동적 저장 공간의 복사 생성, 대입 및 크기가 다른 두 저장 공간 교환 |
| `initializer_list_construction` | `initializer_list_construction.cpp` | `test_initializer_list_construction_modi.cpp` | 정수 인수 해석, 길이 4·5 벡터와 배열, 고정·동적 5×4 행렬과 배열, 동적 열 벡터 |
| `diagonal_matrix_variadic_ctor` | `diagonal_matrix_variadic_ctor.cpp` | `test_diagonal_matrix_variadic_ctor_modi.cpp` | 크기 0·3·4·5·7 대각행렬 생성, 암시적 형 변환 및 대각 원소 확인 |
| `array_cwise` | `array_cwise.cpp` | `test_array_cwise_modi.cpp` | 배열 연산·비교·선택, 실수 및 16비트 부동소수점의 원소별 수학 연산 3,180회 |
| `array_for_matrix` | `array_for_matrix.cpp` | `test_array_for_matrix_modi.cpp` | 벡터 노름과 행렬·배열의 원소별 최솟값 및 최댓값, 빈 벡터 노름 |
| `dynalloc` | `dynalloc.cpp` | `test_dynalloc_modi.cpp` | 1~999바이트 할당 시 주소 정렬과 메모리 쓰기·해제 |
| `integer_types` | `integer_types.cpp` | `test_integer_types_modi.cpp` | 부호 없는 정수의 대입과 동등 비교, 복합 대입 및 행렬 곱 |
| `product_large` | `product_large.cpp` | `test_product_large_modi.cpp` | 입력과 출력이 같은 행렬·벡터 곱, 역행렬 곱 회귀 검사 1622, 캐시 설정과 조회 |
| `numext` | `numext.cpp` | `test_numext_modi.cpp` | 실수 절댓값과 제곱, 복소수 위상, 실수·복소수 제곱근과 역제곱근 |
| `first_aligned` | `first_aligned.cpp` | `test_first_aligned_modi.cpp` | 서로 다른 시작 위치 및 비정렬 주소에서 정렬되는 첫 원소 탐색 |
| `mapstaticmethods` | `mapstaticmethods.cpp` | `test_mapstaticmethods_modi.cpp` | 원본 17개 입력과 Map 계열 24개 진입 위치. 원본 147행의 무조건 통과 대신 연속 구간의 0 기록을 보완 검사로 구분 (17건) |
| `blasutil` | `blasutil.cpp` | `test_blasutil_modi.cpp` | 실수 2종, 행·열 우선 7×8, 오프셋 (2,3), 블록 4. 패킷의 모든 원소를 비교하고 패킷당 결과 1건 기록 (7,600건) |
| `product_symm` | `product_symm.cpp` | `test_product_symm_modi.cpp` | 상·하삼각에서 대칭행렬 복원, 복소수 자기수반 행렬의 전치·켤레·켤레전치 100회. 삭제된 행렬 곱셈은 제외 |
| `symbolic_index` | `symbolic_index.cpp` | `test_symbolic_index_modi.cpp` | C++17 fix 고정 인덱스의 산술·비트 연산 결과 타입 7건. 삭제된 last와 lastp1 제외 (7건) |
| `mixingtypes` | `mixingtypes.cpp` | `test_mixingtypes_modi.cpp` | 3×3·4×4 실수와 복소수의 대각행렬 곱, 내적·외적과 배열 연산 |
| `product_notemporary` | `product_notemporary.cpp` | `test_product_notemporary_modi.cpp` | 원본 스칼라 조합과 1×1 블록의 수치 비교. DenseStorage 계측 지점 삭제로 임시 객체 생성 횟수 제외 (3,000건) |
| `product_mmtr` | `product_mmtr.cpp` | `test_product_mmtr_modi.cpp` | 실수 행·열 우선 삼각 영역의 곱, 누적, 차감, 대각선 제외 및 별칭 검사. 삼각 피연산자 조합은 제외 (560건) |
| `rvalue_types` | `rvalue_types.cpp` | `test_rvalue_types_modi.cpp` | 이동 생성 후 동적 행렬·배열의 주소와 원본 상태 및 고정 배열의 값. 삭제된 할당 금지 스위치, 순열과 별도 스칼라 제외 (300건) |
| `rand` | `rand.cpp` | `test_rand_modi.cpp` | 부호 있는 정수 4종의 -5~5 범위와 모든 값 출현 여부. 대규모 반복과 히스토그램 제외 (2,820건) |
| `array_of_string` | `array_of_string.cpp` | `test_array_of_string_modi.cpp` | 문자열 배열 결합, 복합 대입, 교환 후 결과 비교. 삭제된 스트림 출력 검사 제외 (4건) |
| `fastmath` | `fastmath.cpp` | `test_fastmath_modi.cpp` | 원본 NaN, 무한대, NaN 제거 후 판정 3종 실수. 진단 출력과 실패 완화 제외. 기본 SDK 옵션 사용 (45건) |
| `product_syrk` | `product_syrk.cpp` | `test_product_syrk_modi.cpp` | 실수 행·열 벡터의 삼각 영역 누적, rank-1과 rank-k 갱신 및 보폭 적용 |
| `product_trmm` | `product_trmm.cpp` | `test_product_trmm_modi.cpp` | 실수 상삼각 열 우선 및 하삼각 행 우선의 좌·우 곱, 누적, 전치, 보폭 적용. 단위 대각선 및 벡터 조합 제외 (320건) |
| `meta` | `meta.cpp` | `test_meta_modi.cpp` | 타입 특성, 변환 가능 여부, 반환 타입과 정수 제곱근. 정적 검사는 비교 건수에서 제외 (57건) |
| `nesting_ops` | `nesting_ops.cpp` | `test_nesting_ops_modi.cpp` | 중첩 표현식과 평가 타입, 디버그 단언 검사. 삭제된 임시 객체 생성 횟수 검사 제외 (60건) |
| `sizeof` | `sizeof.cpp` | `test_sizeof_modi.cpp` | 전체 객체 크기 21건과 복소수 배치 2건. 실행 위치는 동적 객체 구성 과정에 해당 (23건) |
| `half_float` | `half_float.cpp` | `test_half_float_modi.cpp` | 산술·변환·삼각함수, 반올림 경계, 정수와 불리언의 비트 표현 및 수치 한계 1,510회 |
| `bfloat16_float` | `bfloat16_float.cpp` | `test_bfloat16_float_modi.cpp` | 산술·변환·삼각함수, 반올림 경계, 정수와 불리언의 비트 표현 및 수치 한계 2,430회 |
| `evaluators` | `evaluators.cpp` | `test_evaluators_modi.cpp` | 복사, 전치, 블록, 대입, 곱셈 및 연산 비용 검사 142건. 원본 144행 Random 범위, 339행 CwiseUnaryView 쓰기, 342행 Select, 489행 행렬 × 대각행렬 등 제외 |
| `packetmath` | `packetmath.cpp` | `test_packetmath_modi.cpp` | ARM64 NEON 패킷, 정수 시프트, 복소수 연산, NaN 전파 및 범용 단일 원소 패킷 103,580회 |
| `sizeoverflow` | `sizeoverflow.cpp` | `test_sizeoverflow_modi.cpp` | 64비트 행렬·벡터 크기 초과와 bad_alloc 처리 27건 |
| `ctorleak` | `ctorleak.cpp` | `test_ctorleak_modi.cpp` | 생성 도중 예외 발생과 객체 정리 60건 |
| `exceptions` | `exceptions.cpp` | `test_exceptions_modi.cpp` | 곱셈·내적 중 예외 발생 및 임시 객체 정리 7건 |
| `dontalign` | `dontalign.cpp` | `test_dontalign_modi.cpp` | 제품의 정렬 해제 설정에서 빌드 오류로 8건 보류. 명시적으로 지정하면 오류를 재현할 수 있습니다. |
| `vectorization_logic` | `vectorization_logic.cpp` | `test_vectorization_logic_modi.cpp` | ARM64 실수 행렬의 대입 및 축약 연산에서 벡터화 방식 선택 검사 72건 |
| `stdvector` | `stdvector.cpp` | `test_stdvector_modi.cpp` | 원본 14~48행. 복사, 크기 변경, 연속 저장 및 원소 추가 후 값 보존 확인. 11종 × 325건 |
| `stdlist` | `stdlist.cpp` | `test_stdlist_modi.cpp` | 원본 15~43행. 앞뒤 원소, 반복자를 통한 복사 결과, 크기 변경 및 원소 추가 확인. 11종 × 24건 |
| `stddeque` | `stddeque.cpp` | `test_stddeque_modi.cpp` | 원본 15~43행. 앞뒤 원소, 반복자를 통한 복사 결과, 크기 변경 및 원소 추가 확인. 11종 × 24건 |

원본에서 가져온 비교는 원본 파일과 줄 번호에 연결됩니다. `block.cpp`의 211~214행은 크기가 0인 행·열 블록을 검사합니다. `lu`에는 원본 750회 비교와 별도로 `supplemental_partial_piv_lu`를 등록했습니다. 고정된 2×2 행렬로 `partialPivLu()`를 호출해 복원 결과를 10회 확인하며, 원본 이식 건수에 포함하지 않습니다. 표에는 이번에 선택한 범위를 표시했습니다. 개별 시험은 `bash functional_tests/run_tests.sh <시험 이름>`으로 실행합니다. 반복 횟수와 검사별 기록 수는 `cases.json`의 `repeats`와 `occurrences`를 기준으로 합니다. 원본과 달라진 조건은 위 보강 내역을 참고합니다.

`lu.cpp`의 `FullPivLU` 검사와, 난수 행렬 선별에 `FullPivLU`를 사용하는 `prec_inverse_4x4.cpp`의 정밀도 검사는 제품에서 해당 구현이 삭제되어 제외했습니다. `inplace_decomposition.cpp`에서는 기존 검증 범위인 부분 피벗 LU 검사만 가져왔습니다. 추가한 일부 이식 시험은 현재 남아 있는 기능을 확인하는 원본 케이스를 선택했습니다. 원본 파일과 브랜치 파일의 1대1 대응은 위 표에서 확인할 수 있으며, 등록은 빌드·시험 통과 여부와 별도로 관리합니다. 원본과 수정 후 제품의 리포트 비교는 동일한 시험 케이스와 실행 조건으로 진행합니다.

## ab0f613 이후 추가한 기능시험 12개

당시 등록한 83개 중 82개를 실행하고 1개는 보류했습니다. 아래 명령은 당시 추가한 12개 중 보류 1개를 제외한 11개를 실행합니다. 당시 예상 비교는 22,473건입니다. 시험별 실행 폴더가 새로 생성되며 기존 결과는 유지됩니다.

```bash
bash functional_tests/run_tests.sh \
  stdvector stdlist stddeque half_float bfloat16_float evaluators \
  ctorleak exceptions sizeoverflow vectorization_logic packetmath
```

표준 컨테이너 3개에서 예상하는 비교는 총 4,103건입니다. 원본의 고정 크기 7종과 가변 크기 4종을 각 1회 호출합니다. `stdvector` 원본의 반복문은 `w`의 첫 원소 주소를 비교하면서 `v`에만 값을 추가하므로 원소 300개를 추가하고 각각 확인합니다. 나머지 두 파일에서는 각 자료형에 대해 24건을 확인합니다.

제품 `Eigen/Core`의 `aligned_allocator`와 C++17 표준 컨테이너를 사용합니다. 세 파일 모두 `Eigen/src/Core/util/Memory.h`의 `allocate`와 `deallocate` 실행 위치를 집계합니다. 제품에 없는 변환·쿼터니언과 컴파일 경고 전용 검사는 제외합니다. 지원 코드에 할당 함수를 별도로 구현하지 않습니다.

## 의존성 검토 대상 31개 파일

제품 `d0af77d` 기준으로 원본 파일 31개 중 9개에서 기능 검사를 선별했습니다. 링크 전용 2개는 기능시험에서 제외하고 20개는 아래 사유로 보류했습니다. 등록 수는 원본 파일별로 집계하며 파일 안의 모든 검사를 이식했다는 의미는 아닙니다.

기존 시험이 끝난 후 변경 사항을 받고 SDK를 불러옵니다. 아래 첫 묶음은 예상 비교 1,690건이며, 비교가 많은 `packetmath` 16,680건은 따로 실행할 수 있습니다. 실행 결과와 실제 추가 확인 함수 수는 로그로 확인합니다.

```bash
bash functional_tests/run_tests.sh half_float bfloat16_float evaluators ctorleak exceptions sizeoverflow vectorization_logic
bash functional_tests/run_tests.sh packetmath
```

- `half_float`와 `bfloat16_float`는 원본 산술·비교·기본 수학함수 검사를 사용합니다. half 증감은 원래 타입으로 비교하고 로그에만 float로 기록합니다.
- `dontalign`, `exceptions`, `vectorization_logic`는 각 시험의 설정을 시험 코드와 공통 지원 코드에 함께 적용합니다. 예외가 비활성화된 환경에서는 예외 시험 3개의 빌드를 중단합니다.
- `vectorization_logic`은 컴파일 시 선택되는 연산 방식을 실행 중 기대값과 비교합니다. 비교 결과와 원시 gcov 자료를 저장합니다. 선택 기준 자체에는 별도 실행 함수가 없어 커버리지를 `NOT_APPLICABLE`로 표시합니다.

### adbb7a2 실행 결과에 따른 조정

- `evaluators` 원본 489행의 기준값 계산에 필요한 `MatrixBase::operator*(const DiagonalBase&)`는 제품에 선언만 있습니다. 이 비교 한 건을 제외했습니다. 488행의 대각행렬 × 행렬 검사는 유지합니다.
- `packetmath`에서 GCC 13.3은 ARM64의 `ptranspose(Packet4f)` 실행을 2731행에 기록했습니다. 해당 오버로드의 시작 위치를 먼저 확인하고, 다른 컴파일러에서 2732행에 기록되면 그 횟수를 사용합니다. 두 줄은 합산하지 않습니다.
- `dontalign`은 `EIGEN_DONT_ALIGN`을 설정하면 `EIGEN_MAX_STATIC_ALIGN_BYTES`가 0이 됩니다. 제품 `XprHelper.h` 202~224행에서 제외한 `compute_default_alignment_helper`를 227행에서 참조합니다. 제품 빌드 제약으로 기록하고 보류합니다. 기존 오류 기록은 유지합니다. 제품 수정 후 `bash functional_tests/run_tests.sh dontalign`으로 확인하고 정상화되면 `cases.json`의 해당 `blocked_reason`을 해제합니다.

`type_alias.cpp`, `bug1213.cpp`, `bug1213_main.cpp`는 컴파일·링크 전용이므로 기능시험 실행 목록과 고객 리포트에서 제외합니다.

| 구분 | 원본 파일 이름(.cpp) | 검토 근거 및 처리 |
|---|---|---|
| 보류 | `unalignedcount` | 원본 계측 분기는 AVX512·AVX·SSE용입니다. 다른 환경에서 상수 비교만 통과하는 경로는 ARM64 검증에 사용하지 않습니다. |
| 보류 | `geo_alignedbox`, `geo_transformations`, `geo_quaternion`, `geo_eulerangles`, `umeyama`, `geo_orthomethods`, `geo_hyperplane`, `geo_parametrizedline` | Geometry에는 Homogeneous만 남았습니다. 해당 시험들의 박스, 변환, 회전, 정합, 직교 연산, 평면 및 직선의 주 구현이 없습니다. |
| 보류 | `bdcsvd`, `upperbidiagonalization` | SVD에는 JacobiSVD와 SVDBase만 남았습니다. BDCSVD와 UpperBidiagonalization을 지원 코드에서 대신 실행하지 않습니다. |
| 보류 | `qr_fullpivoting`, `qr` | QR에는 ColPivHouseholderQR만 남았습니다. 다른 QR 구현을 호출하면 원본과 검증 대상이 달라집니다. |
| 보류 | `stl_iterators`, `indexed_view`, `reshape` | 기본 반복자 구현, 인덱스 수열·뷰 또는 reshape 구현이 없습니다. 별도 고정 인덱스 검사는 symbolic_index에서 관리합니다. |
| 보류 | `stable_norm`, `bandmatrix`, `nestbyvalue`, `eigen2support` | 각각 StableNorm, BandMatrix, NestByValue, Eigen 2 호환 연산의 주 구현이 없어 보류합니다. |

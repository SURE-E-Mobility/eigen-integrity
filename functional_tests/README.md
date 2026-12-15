# Eigen 기능 검증

원본 Eigen `test/` 파일 하나에 브랜치의 시험 파일 하나를 대응시킵니다. 원본 이름 앞에 `test_`를 붙입니다. 시험 지원 헤더 연결이나 케이스 조정이 들어간 파일은 끝에 `_modi`를 붙여 `test_<원본 이름>_modi.cpp`로 관리합니다. 변경 위치와 적용 범위는 `[VERIFICATION]` 주석에 기록합니다. 원본 기준은 Eigen 커밋 `562cfe6bd5a93e133229ba824f09b6a228740306`이며, 저장소 루트의 `data/upstream/`에는 이전에 발췌한 참고 소스와 공통 시험 지원 헤더가 있습니다.

- `support/support.hpp`와 `support/support.cpp`는 입력 생성, 비교, 결과 기록 등 공통 시험 지원 코드입니다. 템플릿은 헤더에 둡니다.
- `cases.json`은 시험별 원본 검사 위치, 반복 횟수와 커버리지 확인 위치를 관리합니다.
- `report/`는 고객 엑셀 양식과 리포트 생성 코드입니다.

## 실행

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

총 21개 파일에서 18,305회 비교를 예상합니다. 그중 `numext`는 원본의 내부 100회 반복을 포함해 8,060회입니다. 비교 횟수는 고유 시험 케이스 수와 다릅니다. 진행 도중 중단되면 위 목록에서 완료한 시험을 빼고 재실행할 수 있습니다.

현재 PC의 시험별 최신 실행 결과와 비교 진행률은 다른 WSL 터미널에서도 조회할 수 있습니다.

```bash
bash functional_tests/show_status.sh
watch -n 5 bash functional_tests/show_status.sh lu
```

`NO_LOG`는 이 PC에 해당 시험의 실행 기록이 없음을 뜻합니다. `NO_SUMMARY`는 최종 로그가 없고 실행 프로세스도 확인되지 않은 상태입니다. `INTERRUPTED`는 종료 코드 130 또는 143이 남은 실행을 뜻합니다. 진행률은 각 실행 폴더에 저장된 `cases.json`을 기준으로 계산합니다. 조회 명령은 생성된 파일을 읽기만 하므로 `watch`에서 `Ctrl+C`를 눌러도 다른 터미널의 시험은 계속 실행됩니다.

`all`은 표 순서대로 실행하며, 각 시험의 결과는 `report/<시험 이름>/run_*/`에 저장합니다. `summary.json`은 빌드·시험·커버리지 상태, `observations.csv`는 각 비교의 결과를 기록합니다. 수집한 로그를 바탕으로 고객 양식의 `SWUnitTestReport.xlsx`를 생성합니다. 함수 실행 여부는 제품 헤더의 gcov 기록으로 판단합니다. `block`의 반환문처럼 한 문장이 두 줄에 걸칠 때는 등록한 두 줄 중 실행 기록이 있는 한 줄만 사용합니다. 두 줄의 횟수를 더하지 않으며, 실제 집계한 줄 번호를 `summary.json`에 남깁니다. 일부 확인 위치에 실행 기록이 없어도 시험 판정과 커버리지 상태는 각각 확인할 수 있습니다.

## 적용 범위

| 실행 이름 | 원본 `test/` 파일 | 브랜치의 실행 파일 | 반영 범위 |
|---|---|---|---|
| `determinant` | `determinant.cpp` | `test_determinant_modi.cpp` | 원본 전체 검사와 가변 크기 입력 |
| `inverse` | `inverse.cpp` | `test_inverse_modi.cpp` | 원본 전체 검사 |
| `lu` | `lu.cpp` | `test_lu_modi.cpp` | 부분 피벗 LU의 분해·복원·풀이·조건수·초기화 검사 |
| `inplace_decomposition` | `inplace_decomposition.cpp` | `test_inplace_decomposition_modi.cpp` | 부분 피벗 LU의 고정·가변 크기 제자리 분해 |
| `prec_inverse_4x4` | `prec_inverse_4x4.cpp` | `test_prec_inverse_4x4_modi.cpp` | 원본 4×4 순열행렬 검사 |
| `product_small` | `product_small.cpp` | `test_product_small_modi.cpp` | 고정·가변 크기 벡터의 곱 |
| `cholesky` | `cholesky.cpp` | `test_cholesky_modi.cpp` | 실수 2×2 LLT·LDLT의 상·하삼각 복원 및 연립방정식 풀이 |
| `geo_homogeneous` | `geo_homogeneous.cpp` | `test_geo_homogeneous_modi.cpp` | 3차원·8차원 벡터와 열 단위 동차좌표 변환·정규화 |
| `householder` | `householder.cpp` | `test_householder_modi.cpp` | 실수 2×2 Householder 반사 변환 |
| `jacobi` | `jacobi.cpp` | `test_jacobi_modi.cpp` | 실수 3×3 Jacobi 회전 |
| `qr_colpivoting` | `qr_colpivoting.cpp` | `test_qr_colpivoting_modi.cpp` | 실수 가변 크기 열 피벗 QR |
| `jacobisvd` | `jacobisvd.cpp` | `test_jacobisvd_modi.cpp` | 실수 3×3의 특잇값과 일반·전치·켤레전치 연립방정식 풀이 |
| `corners` | `corners.cpp` | `test_corners_modi.cpp` | 원본 전체 검사. 가변·고정 크기와 const·비const 코너 및 행·열 블록 |
| `resize` | `resize.cpp` | `test_resize_modi.cpp` | 원본 전체 검사. 행렬과 행·열 벡터의 resizeLike 및 크기 확인 |
| `array_replicate` | `array_replicate.cpp` | `test_array_replicate_modi.cpp` | 원본 전체 검사. 가변·고정 반복과 행별·열별 반복 |
| `diagonal` | `diagonal.cpp` | `test_diagonal_modi.cpp` | 크기가 정해진 입력의 주 대각선, 위·아래 대각선과 빈 대각선 검사 |
| `array_reverse` | `array_reverse.cpp` | `test_array_reverse_modi.cpp` | 원본 고정 크기 2×2 및 4×4 반전, 제자리 반전과 역순 대입 |
| `constructor` | `constructor.cpp` | `test_constructor_modi.cpp` | 원본의 스칼라 초기화와 가변 크기 생성자 검사 |
| `commainitializer` | `commainitializer.cpp` | `test_commainitializer_modi.cpp` | 원본 3×3 정상 입력 검사. 스칼라와 열 벡터 및 행 표현식 입력 |
| `swap` | `swap.cpp` | `test_swap_modi.cpp` | 원본 고정·가변 크기의 정상 교환, 저장 순서가 다른 행렬 및 블록·전치 표현식 |
| `adjoint` | `adjoint.cpp` | `test_adjoint_modi.cpp` | 전치·켤레전치, 내적과 제자리 변환 |
| `conservative_resize` | `conservative_resize.cpp` | `test_conservative_resize_modi.cpp` | 가변 행렬과 행벡터의 크기 변경 전후 데이터 보존 |
| `mapped_matrix` | `mapped_matrix.cpp` | `test_mapped_matrix_modi.cpp` | 정렬·비정렬 메모리의 행렬 뷰 읽기와 쓰기 |
| `mapstride` | `mapstride.cpp` | `test_mapstride_modi.cpp` | 고정·가변 간격으로 벡터 데이터를 읽고 쓰는 Map |
| `ref` | `ref.cpp` | `test_ref_modi.cpp` | Ref로 원본 행렬과 블록 참조 및 변경 전파 |
| `redux` | `redux.cpp` | `test_redux_modi.cpp` | 합·평균·곱·최솟값·최댓값과 빈 블록의 집계 |
| `product_extra` | `product_extra.cpp` | `test_product_extra_modi.cpp` | 행렬 곱과 스칼라 곱을 섞은 원본 회귀 시험 |
| `nullary` | `nullary.cpp` | `test_nullary_modi.cpp` | 단위행렬·상수행렬 생성, 동적 벡터의 LinSpaced 회귀 시험 |
| `visitor` | `visitor.cpp` | `test_visitor_modi.cpp` | 최솟값·최댓값과 위치, NaN 전파 옵션 |
| `linearstructure` | `linearstructure.cpp` | `test_linearstructure_modi.cpp` | 행렬·벡터의 사칙연산과 복합 대입 |
| `selfadjoint` | `selfadjoint.cpp` | `test_selfadjoint_modi.cpp` | 상·하삼각 뷰에서 대칭 행렬 생성과 더하기·빼기 |
| `permutationmatrices` | `permutationmatrices.cpp` | `test_permutationmatrices_modi.cpp` | Map에 순열 및 역순열을 대입하는 원본 회귀 시험 |
| `diagonalmatrices` | `diagonalmatrices.cpp` | `test_diagonalmatrices_modi.cpp` | 대각 표현식 변환·대입, 대각행렬이 왼쪽인 곱 |
| `smallvectors` | `smallvectors.cpp` | `test_smallvectors_modi.cpp` | 2·3·4요소 벡터의 생성과 x·y·z·w 접근 |
| `vectorwiseop` | `vectorwiseop.cpp` | `test_vectorwiseop_modi.cpp` | 행·열 단위 벡터 대입, 덧셈, 뺄셈 |
| `block` | `block.cpp` | `test_block_modi.cpp` | 행·열·블록과 중첩 블록, 고정 크기 벡터 구간 |
| `is_same_dense` | `is_same_dense.cpp` | `test_is_same_dense_modi.cpp` | 행렬·블록·Ref가 같은 메모리 구간을 참조하는지 확인 |
| `basicstuff` | `basicstuff.cpp` | `test_basicstuff_modi.cpp` | 행렬과 벡터의 요소 읽기·쓰기, 근사 비교 |
| `miscmatrices` | `miscmatrices.cpp` | `test_miscmatrices_modi.cpp` | 1×1 행렬의 상수 생성과 대각 원소 대입 |
| `product_selfadjoint` | `product_selfadjoint.cpp` | `test_product_selfadjoint_modi.cpp` | 대칭행렬의 상·하삼각 영역과 부분 블록 갱신 |
| `product_trmv` | `product_trmv.cpp` | `test_product_trmv_modi.cpp` | 삼각행렬과 벡터의 좌우 곱, 전치 및 켤레 |
| `product_trsolve` | `product_trsolve.cpp` | `test_product_trsolve_modi.cpp` | 4×4 삼각행렬의 왼쪽·오른쪽 풀이, solveInPlace 및 solve |
| `triangular` | `triangular.cpp` | `test_triangular_modi.cpp` | 삼각행렬 판별, 덧셈과 대입 |
| `special_numbers` | `special_numbers.cpp` | `test_special_numbers_modi.cpp` | 일반 값·NaN·무한대 구분, 원본의 10 × g_repeat 적용 |
| `zerosized` | `zerosized.cpp` | `test_zerosized_modi.cpp` | 빈 벡터의 합·곱·노름·크기와 최솟값·최댓값 조회 오류 |
| `dense_storage` | `dense_storage.cpp` | `test_dense_storage_modi.cpp` | 고정·동적 저장 공간의 복사 생성, 대입 및 크기가 다른 두 저장 공간 교환 |
| `initializer_list_construction` | `initializer_list_construction.cpp` | `test_initializer_list_construction_modi.cpp` | 초기화 목록으로 길이 4 벡터와 배열, 고정·동적 5×4 행렬 생성 |
| `diagonal_matrix_variadic_ctor` | `diagonal_matrix_variadic_ctor.cpp` | `test_diagonal_matrix_variadic_ctor_modi.cpp` | 크기 3·4·7 대각행렬 생성과 대각 원소 확인 |
| `array_cwise` | `array_cwise.cpp` | `test_array_cwise_modi.cpp` | 배열 복사, 스칼라 연산과 Map을 통한 원소별 연산 |
| `array_for_matrix` | `array_for_matrix.cpp` | `test_array_for_matrix_modi.cpp` | 벡터 노름과 행렬·배열의 원소별 최솟값 및 최댓값 |
| `dynalloc` | `dynalloc.cpp` | `test_dynalloc_modi.cpp` | 1~999바이트 할당 시 주소 정렬과 메모리 쓰기·해제 |
| `integer_types` | `integer_types.cpp` | `test_integer_types_modi.cpp` | 부호 없는 정수 행렬의 형식과 동등 비교, 덧셈·뺄셈 |
| `product_large` | `product_large.cpp` | `test_product_large_modi.cpp` | 입력과 출력이 같은 행렬·벡터 곱, 역행렬 곱 회귀 검사 1622 |
| `numext` | `numext.cpp` | `test_numext_modi.cpp` | 실수의 절댓값과 절댓값 제곱, 원본 내부 반복 100회 |
| `first_aligned` | `first_aligned.cpp` | `test_first_aligned_modi.cpp` | 서로 다른 시작 위치 및 비정렬 주소에서 정렬되는 첫 원소 탐색 |

원본에서 가져온 비교는 원본 파일과 줄 번호에 연결됩니다. `block.cpp`의 211~214행은 크기가 0인 행·열 블록을 검사합니다. `lu`에는 원본 750회 비교와 별도로 `supplemental_partial_piv_lu`를 등록했습니다. 고정된 2×2 행렬로 `partialPivLu()`를 호출해 복원 결과를 10회 확인하며, 원본 이식 건수에 포함하지 않습니다. 표에는 이번에 선택한 범위를 표시했습니다. 개별 시험은 `bash functional_tests/run_tests.sh <시험 이름>`으로 실행합니다. 원본 시험에 반복문 밖에서 실행하도록 정의된 항목은 1회로 등록했습니다.

`lu.cpp`의 `FullPivLU` 검사와, 난수 행렬 선별에 `FullPivLU`를 사용하는 `prec_inverse_4x4.cpp`의 정밀도 검사는 제품에서 해당 구현이 삭제되어 제외했습니다. `inplace_decomposition.cpp`에서는 기존 검증 범위인 부분 피벗 LU 검사만 가져왔습니다. 추가한 일부 이식 시험은 현재 남아 있는 기능을 확인하는 원본 케이스를 선택했습니다. 원본 파일과 브랜치 파일의 1대1 대응은 위 표에서 확인할 수 있으며, 등록은 빌드·시험 통과 여부와 별도로 관리합니다. 원본과 수정 후 제품의 리포트 비교는 동일한 시험 케이스와 실행 조건으로 진행합니다.

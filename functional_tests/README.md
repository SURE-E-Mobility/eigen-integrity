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

`all`은 표 순서대로 실행하며, 각 시험의 결과는 `report/<시험 이름>/run_*/`에 저장합니다. `summary.json`은 빌드·시험·커버리지 상태, `observations.csv`는 각 비교의 결과를 기록합니다. 수집한 로그를 바탕으로 고객 양식의 `SWUnitTestReport.xlsx`를 생성합니다. 함수 실행 여부는 제품 헤더의 gcov 기록으로 판단합니다. 일부 확인 위치에 실행 기록이 없어도 시험 판정과 커버리지 상태는 각각 확인할 수 있습니다.

## 적용 범위

| 실행 이름 | 원본 `test/` 파일 | 브랜치의 실행 파일 | 반영 범위 |
|---|---|---|---|
| `determinant` | `determinant.cpp` | `test_determinant_modi.cpp` | 원본 전체 검사와 가변 크기 입력 |
| `inverse` | `inverse.cpp` | `test_inverse_modi.cpp` | 원본 전체 검사 |
| `lu` | `lu.cpp` | `test_lu_modi.cpp` | 부분 피벗 LU의 분해·복원·풀이·조건수·초기화 검사 |
| `inplace_decomposition` | `inplace_decomposition.cpp` | `test_inplace_decomposition_modi.cpp` | 부분 피벗 LU의 고정·가변 크기 제자리 분해 |
| `prec_inverse_4x4` | `prec_inverse_4x4.cpp` | `test_prec_inverse_4x4_modi.cpp` | 원본 4×4 순열행렬 검사 |
| `product_small` | `product_small.cpp` | `test_product_small_modi.cpp` | 고정·가변 크기 벡터의 곱 |
| `cholesky` | `cholesky.cpp` | `test_cholesky_modi.cpp` | 실수 2×2 LLT 복원 |
| `geo_homogeneous` | `geo_homogeneous.cpp` | `test_geo_homogeneous_modi.cpp` | 3차원 벡터의 동차좌표 변환 |
| `householder` | `householder.cpp` | `test_householder_modi.cpp` | 실수 2×2 Householder 반사 변환 |
| `jacobi` | `jacobi.cpp` | `test_jacobi_modi.cpp` | 실수 3×3 Jacobi 회전 |
| `qr_colpivoting` | `qr_colpivoting.cpp` | `test_qr_colpivoting_modi.cpp` | 실수 가변 크기 열 피벗 QR |
| `jacobisvd` | `jacobisvd.cpp` | `test_jacobisvd_modi.cpp` | 실수 3×3 Jacobi SVD |
| `corners` | `corners.cpp` | `test_corners_modi.cpp` | 원본 전체 검사. 가변·고정 크기와 const·비const 코너 및 행·열 블록 |
| `resize` | `resize.cpp` | `test_resize_modi.cpp` | 원본 전체 검사. 행렬과 행·열 벡터의 resizeLike 및 크기 확인 |
| `array_replicate` | `array_replicate.cpp` | `test_array_replicate_modi.cpp` | 원본 전체 검사. 가변·고정 반복과 행별·열별 반복 |
| `diagonal` | `diagonal.cpp` | `test_diagonal_modi.cpp` | 크기가 정해진 입력의 주 대각선, 위·아래 대각선과 빈 대각선 검사 |
| `array_reverse` | `array_reverse.cpp` | `test_array_reverse_modi.cpp` | 원본 고정 크기 2×2 및 4×4 반전, 제자리 반전과 역순 대입 |
| `constructor` | `constructor.cpp` | `test_constructor_modi.cpp` | 원본의 스칼라 초기화와 가변 크기 생성자 검사 |
| `commainitializer` | `commainitializer.cpp` | `test_commainitializer_modi.cpp` | 원본 3×3 정상 입력 검사. 스칼라와 열 벡터 및 행 표현식 입력 |
| `swap` | `swap.cpp` | `test_swap_modi.cpp` | 원본 고정·가변 크기의 정상 교환, 저장 순서가 다른 행렬 및 블록·전치 표현식 |

`lu.cpp`의 `FullPivLU` 검사와, 난수 행렬 선별에 `FullPivLU`를 사용하는 `prec_inverse_4x4.cpp`의 정밀도 검사는 제품에서 해당 구현이 삭제되어 제외했습니다. `inplace_decomposition.cpp`에서는 기존 검증 범위인 부분 피벗 LU 검사만 가져왔습니다. 추가한 일부 이식 시험은 현재 남아 있는 기능을 확인하는 원본 케이스를 선택했습니다. 원본 파일과 브랜치 파일의 1대1 대응은 위 표에서 확인할 수 있으며, 등록은 빌드·시험 통과 여부와 별도로 관리합니다. 원본과 수정 후 제품의 리포트 비교는 동일한 시험 케이스와 실행 조건으로 진행합니다.

# Eigen 기능 검증

원본 Eigen `test/`의 파일을 기준으로 시험을 구성합니다. `<원본 이름>_modi.cpp`에는 현재 제품으로 수행할 수 있는 검사를 둡니다. 원본의 검사식과 허용 오차를 유지하고, 실행 연결 또는 검사 범위를 조정한 곳에는 `[VERIFICATION]` 주석을 남깁니다. 원본 대조 파일은 저장소 루트의 `data/upstream/`에 있습니다.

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

| 실행 이름 | 원본 `test/` 파일 | 반영 범위 |
|---|---|---|
| `determinant` | `determinant.cpp` | 원본 전체 검사와 가변 크기 입력 |
| `inverse` | `inverse.cpp` | 원본 전체 검사 |
| `lu` | `lu.cpp` | 부분 피벗 LU의 분해·복원·풀이·조건수·초기화 검사 |
| `inplace_decomposition` | `inplace_decomposition.cpp` | 부분 피벗 LU의 고정·가변 크기 제자리 분해 |
| `prec_inverse_4x4` | `prec_inverse_4x4.cpp` | 원본 4×4 순열행렬 검사 |
| `product_small` | `product_small.cpp` | 고정·가변 크기 벡터의 곱 |
| `cholesky` | `cholesky.cpp` | 실수 2×2 LLT 복원 |
| `geo_homogeneous` | `geo_homogeneous.cpp` | 3차원 벡터의 동차좌표 변환 |
| `householder` | `householder.cpp` | 실수 2×2 Householder 반사 변환 |
| `jacobi` | `jacobi.cpp` | 실수 3×3 Jacobi 회전 |
| `qr_colpivoting` | `qr_colpivoting.cpp` | 실수 가변 크기 열 피벗 QR |
| `jacobisvd` | `jacobisvd.cpp` | 실수 3×3 Jacobi SVD |

`lu.cpp`의 `FullPivLU` 검사와, 난수 행렬 선별에 `FullPivLU`를 사용하는 `prec_inverse_4x4.cpp`의 정밀도 검사는 제품에서 해당 구현이 삭제되어 제외했습니다. `inplace_decomposition.cpp`에서는 기존 검증 범위인 부분 피벗 LU 검사만 가져왔습니다. 나머지 파일도 기존 검증에서 사용한 검사 범위를 적용했습니다. 원본 제품과 수정 후 제품 간 리포트 비교는 이번 파일 구조 이관 후에 수행합니다.

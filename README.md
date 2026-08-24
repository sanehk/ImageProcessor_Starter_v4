# ImageProcessor / ThreeCircleDemo

C++17로 작성한 두 개의 독립 프로젝트입니다.

- `ImageProcessor`: STL만 사용하는 24비트 BMP 이미지 처리 Console 애플리케이션
- `ThreeCircleDemo`: 세 점의 외접원을 직접 그리는 MFC Dialog 애플리케이션

## 개발 환경

- Windows
- Visual Studio 2022
- Platform Toolset: `v143`
- Language Standard: C++17 (`/std:c++17`)
- `ThreeCircleDemo` 빌드에는 Visual Studio의 MFC 구성 요소가 필요합니다.

## 솔루션 구성

```text
ImageProcessor.sln
├─ ImageProcessor       # Console / STL only
└─ ThreeCircleDemo      # MFC Dialog
```

### ImageProcessor

- 제공된 `BmpParser`와 `ImageBuffer`를 이용한 24비트 무압축 BMP 입출력
- `FilterBase` 추상 인터페이스와 필터 팩터리
- Grayscale, 밝기, 대비, Threshold, 3×3 Blur/Sharpen, Histogram
- 쉼표로 여러 필터를 순서대로 연결하는 필터 파이프라인
- 행 단위 `std::thread` 병렬 처리
- 필터별 처리 시간과 성공·실패 로그
- 모든 worker의 예외 회수와 `join()` 보장

### ThreeCircleDemo

- 처음 세 번의 클릭 지점과 좌표 표시
- 세 점을 지나는 외접원 계산
- 점 드래그 중 외접원 실시간 갱신
- 사용자 입력 반지름과 외접원 두께
- 초기화와 랜덤 이동
- 500ms 간격, 총 10회의 worker thread 갱신
- worker는 사용자 정의 메시지만 전송하고 UI 상태는 UI 스레드에서만 변경
- 초기화·재실행·종료 시 중지 요청 후 `join()`
- 실행 세대 번호로 초기화 전에 대기 중이던 메시지 무시
- `CDC::SetPixelV()` 기반 직접 원 래스터화

`Ellipse`, `FillPolygon`, `DrawPolygon`, GDI+는 사용하지 않습니다.

## 빌드

Visual Studio에서 `ImageProcessor.sln`을 열고 `Debug|x64` 또는 `Release|x64`로 솔루션을 빌드합니다.

명령행에서는 다음과 같이 빌드할 수 있습니다.

```powershell
msbuild .\ImageProcessor.sln /m /p:Configuration=Release /p:Platform=x64
```

실행 파일은 솔루션의 `x64\<Configuration>` 디렉터리에 생성됩니다.

## ImageProcessor 사용법

```text
ImageProcessor.exe --input <입력.bmp> --output <출력.bmp> --filter <필터> [옵션]
ImageProcessor.exe --input <입력.bmp> --output <출력.bmp> --pipeline <필터목록> [옵션]
```

| 옵션 | 설명 |
| --- | --- |
| `-i`, `--input <path>` | 입력 24비트 무압축 BMP |
| `-o`, `--output <path>` | 출력 BMP 경로 |
| `-f`, `--filter <name>` | 아래 지원 필터 중 하나 |
| `--pipeline <list>` | 쉼표로 구분한 필터 목록 |
| `--threads <1~16>` | worker 수, 기본값 1 |
| `--log <path>` | 실행 로그를 파일 끝에 추가 |

### 지원 필터

| 필터 | 설명 |
| --- | --- |
| `grayscale` | RGB 가중 명도로 흑백 변환 |
| `brightness:<-255~255>` | 각 색상 채널에 밝기 보정값 추가 |
| `contrast:<0~200>` | 128을 기준으로 대비 조절, 100은 원본 |
| `threshold:<0~255>` | 임계값 기준으로 검은색 또는 흰색 변환 |
| `blur` | 3×3 평균 커널 적용 |
| `sharpen` | 3×3 선명화 커널 적용 |
| `histogram` | 명도 0~255 분포를 콘솔에 출력하고 이미지는 유지 |

### 실행 예시

```powershell
# Grayscale
.\x64\Release\ImageProcessor.exe `
  --input .\Resource\1_astronaut.bmp `
  --output .\Resource\1_astronaut_grayscale.bmp `
  --filter grayscale

# Threshold
.\x64\Release\ImageProcessor.exe `
  --input .\Resource\4_text_page.bmp `
  --output .\Resource\4_text_page_threshold.bmp `
  --filter threshold:128

# Blur
.\x64\Release\ImageProcessor.exe `
  --input .\Resource\1_astronaut.bmp `
  --output .\Resource\1_astronaut_blur.bmp `
  --filter blur `
  --threads 4

# Sharpen
.\x64\Release\ImageProcessor.exe `
  --input .\Resource\2_coffee.bmp `
  --output .\Resource\2_coffee_sharpen.bmp `
  --filter sharpen `
  --threads 4

# Pipeline + multithreading + log
.\x64\Release\ImageProcessor.exe `
  --input .\Resource\3_chelsea_cat.bmp `
  --output .\Resource\3_chelsea_cat_pipeline.bmp `
  --pipeline "grayscale,blur,threshold:128" `
  --threads 4 `
  --log .\ImageProcessor.log

# Brightness + contrast
.\x64\Release\ImageProcessor.exe `
  --input .\Resource\2_coffee.bmp `
  --output .\Resource\2_coffee_adjusted.bmp `
  --pipeline "brightness:20,contrast:120" `
  --threads 4

# Histogram
.\x64\Release\ImageProcessor.exe `
  --input .\Resource\1_astronaut.bmp `
  --output .\Resource\1_astronaut_histogram.bmp `
  --filter histogram `
  --threads 4
```

## ThreeCircleDemo 사용법

`ThreeCircleDemo` 프로젝트를 시작 프로젝트로 선택하거나 다음 파일을 실행합니다.

```powershell
.\x64\Release\ThreeCircleDemo.exe
```

1. 클릭점 반지름과 외접원 두께를 입력합니다.
2. 흰색 영역을 세 번 클릭합니다.
3. 검은 클릭점과 세 점을 지나는 외접원이 표시됩니다.
4. 클릭점 하나를 누른 채 이동하면 외접원이 함께 갱신됩니다.
5. `랜덤 이동`은 500ms마다 총 10번 점을 이동합니다.
6. `초기화`는 worker를 중지하고 모든 점과 외접원을 제거합니다.

## 종료 코드

| 코드 | 의미 |
| ---: | --- |
| 0 | 정상 완료 |
| 1 | 예상하지 못한 일반 오류 |
| 2 | BMP 입력 또는 출력 오류 |
| 3 | 필터 또는 필터 파라미터 오류 |
| 4 | 명령행 인자 오류 |

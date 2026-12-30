# minishell

bash를 본떠 C로 만든 작은 셸입니다.
입력한 명령을 토큰으로 나누고 해석해 직접 프로세스를 만들고, 파이프와 리다이렉션으로 연결해 실행합니다.

![실행 화면](docs/images/demo.gif)

## 주요 기능

- `PATH`에서 명령을 찾거나 경로를 직접 지정해 실행
- 파이프 `|`로 여러 명령 연결
- 리다이렉션 `<` `>` `>>`와 heredoc `<<`
- 환경 변수 `$NAME`, 직전 종료 상태 `$?`, 홈 디렉터리 `~` 확장
- 작은따옴표와 큰따옴표 처리
- 명령 히스토리 (`↑` `↓`)

### 내장 명령어

| 명령 | 동작 |
| --- | --- |
| `echo [-n]` | 문자열 출력 |
| `cd [경로 \| -]` | 디렉터리 이동 |
| `pwd` | 현재 디렉터리 출력 |
| `export [이름=값 ...]` | 환경 변수 설정, 인자가 없으면 목록 출력 |
| `unset [이름 ...]` | 환경 변수 삭제 |
| `env` | 환경 변수 목록 출력 |
| `exit [코드]` | 셸 종료 |

### 단축키

| 입력 | 동작 |
| --- | --- |
| `Ctrl-C` | 입력 취소 / 실행 중인 명령 중단 |
| `Ctrl-D` | 셸 종료 |
| `Ctrl-\` | 실행 중인 명령 강제 종료 |

## 빌드와 실행

readline 개발 패키지가 필요합니다. (Ubuntu / Debian 기준)

```sh
sudo apt install build-essential libreadline-dev
make
./minishell
```

## 동작 과정

```
입력 → 토큰화 → 파싱 → 실행
```

1. **토큰화**: 입력을 단어와 기호(`|` `<` `>`)로 나누고, 따옴표와 환경 변수를 처리합니다.
2. **파싱**: 토큰을 명령 단위로 묶어 연결 리스트로 만들고, 문법 오류를 검사하고 heredoc 내용을 받습니다.
3. **실행**: 내장 명령어는 셸에서 바로 실행하고, 외부 명령이나 파이프, 리다이렉션이 있는 명령은 자식 프로세스에서 실행합니다.

환경 변수는 이진 탐색 트리로 관리합니다.

## 구조

```
src/
├── main.c          메인 루프
├── prompt/         프롬프트와 입력
├── parser/         토큰화, 파싱, heredoc
├── execute_cmd/    명령 실행, 파이프, 리다이렉션
├── builtin/        내장 명령어
├── environment/    환경 변수
├── signal/         시그널 처리
├── malloc/         문자열 복사
└── safe/           malloc, fork, pipe 오류 처리
```

## Authors

<table>
  <tr>
    <td align="center">
      <a href="https://github.com/kanghyki">
        <img src="https://github.com/kanghyki.png?size=100" width="100" alt="kanghyki"><br>
        <b>kanghyki</b>
      </a>
    </td>
    <td align="center">
      <a href="https://github.com/Joo-hyun-Kang">
        <img src="https://github.com/Joo-hyun-Kang.png?size=100" width="100" alt="Joo-hyun-Kang"><br>
        <b>Joo-hyun-Kang</b>
      </a>
    </td>
  </tr>
</table>

#include <stdio.h>      // printf, scanf
#include <stdlib.h>     // rand, srand
#include <time.h>       // time, clock

int main(void)
{
    int ball[3];                 // 정답(난수) 3개 저장 배열
    srand(time(NULL));           // 난수 초기화

    // 시간 측정을 위한 변수
    clock_t start = clock();     // 프로그램(게임) 시작 시간 기록
    clock_t end;                 // 종료 시간
    clock_t time_used;           // 걸린 시간 저장

    // -------------------------------
    // 중복 없는 3자리 난수 생성
    // -------------------------------
    do {
        ball[0] = rand() % 10;   // 0~9 난수
        ball[1] = rand() % 10;
        ball[2] = rand() % 10;
    } while (ball[0] == ball[1] || ball[0] == ball[2] || ball[1] == ball[2]);

    int input[3];            // 사용자 입력
    int strike_count, ball_count, out_count;
    int try_count = 0;       // 시도 횟수

    // -------------------------------
    // 게임 반복 시작
    // -------------------------------
    while (1) {

        printf("\n숫자 3개를 입력하세요 (공백으로 구분): ");
        scanf("%d %d %d", &input[0], &input[1], &input[2]);

        strike_count = 0;    // 매 턴 초기화
        ball_count = 0;

        // -------------------------------
        // Strike / Ball 판정
        // -------------------------------
        for (int i = 0; i < 3; i++) {
            if (input[i] == ball[i]) {
                // 같은 자리 → Strike
                strike_count++;
            }
            else if (input[i] == ball[(i+1)%3] || input[i] == ball[(i+2)%3]) {
                // 다른 자리에 존재 → Ball
                ball_count++;
            }
        }

        // Out 계산: 전체 3개 - (Strike + Ball)
        out_count = 3 - (strike_count + ball_count);

        try_count++;

        // -------------------------------
        // 3 Strike → Home Run!
        // -------------------------------
        if (strike_count == 3) {

            end = clock();                      // 종료 시간 기록
            time_used = end - start;            // 걸린 CPU 시간
            double seconds = (double)time_used / CLOCKS_PER_SEC;  // 초 단위 변환

            printf("\n축하합니다! Home Run!\n");
            printf("%d번 만에 맞추셨습니다!\n", try_count);
            printf("걸린 시간: %.3f초\n", seconds);

            break;      // 게임 종료
        }
        else {
            printf("%d Strike, %d Ball, %d Out\n", 
                   strike_count, ball_count, out_count);
        }
    }

    return 0;   // 프로그램 종료
}
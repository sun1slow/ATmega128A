#include <avr/io.h>       // AVR GPIO 및 하드웨어 레지스터 정의
#include <stdint.h>       // uint8_t, uint16_t 자료형 정의
#include <util/delay.h>   // _delay_ms() 함수 사용

#define LED_DDR     DDRD
#define LED_PORT    PORTD
#define BUTTON_DDR  DDRG
#define BUTTON_PIN  PING
#define BUTTON_ON   0
#define BUTTON_OFF  1
#define BUTTON_TOG  2

enum {PUSHED, RELEASED};
enum {NO_ACT, ACT_PUSH, ACT_RELEASE};

typedef struct 
{
    volatile uint8_t    *ddr;
    volatile uint8_t    *pin;
    uint8_t             btnPin;
    uint8_t             prevState;
}BUTTON_cfg;

void buttonInit(BUTTON_cfg *button, volatile uint8_t *ddr, volatile uint8_t *pin, uint8_t pinNum)
{
    button->ddr = ddr;
    button->pin = pin;
    button->btnPin = pinNum;
    button->prevState = RELEASED;       // 초기화 할때..아무것도 안누른 상태로 시작 하려고 해
    *button->ddr &= ~(1 << button->btnPin);
}

uint8_t buttonGetState(BUTTON_cfg *button)
{
    uint8_t currState = *button->pin & (1 << button->btnPin);       // 버튼의 상태를 읽어옴

    if((currState == PUSHED) && (button->prevState == RELEASED))    // 버튼을 안누른 상태에서 누르면
    {
        _delay_ms(50);                                              // 채터링 방지를 위한 디바운스 코드
        button->prevState = PUSHED;                                 // 버튼의 상태를 누른 상태로 변경하고
        return ACT_PUSH;                                            // 리턴값을 눌렀다고 반환
    }
    else if((currState != PUSHED) && (button->prevState == PUSHED)) // 버튼을 누른 상태에서 손을 떼면
    {
        _delay_ms(50);                                             // debounce code
        button->prevState = RELEASED;                               // 버튼의 상태를 안 누른 상태로 변경하고
        return ACT_RELEASE;                                       // 리턴값을 버튼이 떨어졌음을 반환
    }

    return NO_ACT;                                                   // 아무것도 안했을때...안했다고 반환
}

int main()
{
    LED_DDR = 0xFF;                     // LED 포트 출력 설정

    BUTTON_cfg btnOn;
    BUTTON_cfg btnOff;
    //BUTTON_cfg btnTog;

    // Init 할꺼임
    buttonInit(&btnOn, &BUTTON_DDR, &BUTTON_PIN, BUTTON_ON);
    buttonInit(&btnOff, &BUTTON_DDR, &BUTTON_PIN, BUTTON_OFF);

    while (1)
    {
        if(buttonGetState(&btnOn) == ACT_RELEASE)
        {
            LED_PORT = 0xFF;
        }
        if(buttonGetState(&btnOff) == ACT_RELEASE)
        {
            LED_PORT = 0x00;
        }
    }
}
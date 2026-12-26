#include <CH58x_common.h>
#include <string.h>

#define LED GPIO_Pin_8
#define SEND(s) UART2_SendString((uint8_t *)(s), sizeof(s) - 1)

int main(void)
{
    SetSysClock(CLK_SOURCE_PLL_60MHz);
    GPIOA_SetBits(LED | GPIO_Pin_7);
    GPIOA_ModeCfg(LED | GPIO_Pin_7, GPIO_ModeOut_PP_5mA);
    GPIOA_ModeCfg(GPIO_Pin_6, GPIO_ModeIN_PU);
    UART2_DefInit();
    UART2_BaudRateCfg(115200);
    SEND("READY\r\n");

    char line[3];
    unsigned length = 0;
    for (;;) {
        if (!R8_UART2_RFC) continue;
        char c = UART2_RecvByte();
        if (c != '\r' && c != '\n') {
            if (c >= 'a' && c <= 'z') c -= 'a' - 'A';
            if (length < sizeof line) line[length++] = c;
            else length = sizeof line + 1; // Discard overlong lines until EOL.
            continue;
        }
        if (!length) continue;
        if (length == 2 && !memcmp(line, "ON", 2)) {
            GPIOA_ResetBits(LED);
            SEND("ON\r\n");
        } else if (length == 3 && !memcmp(line, "OFF", 3)) {
            GPIOA_SetBits(LED);
            SEND("OFF\r\n");
        } else {
            SEND("ERR\r\n");
        }
        length = 0;
    }
}

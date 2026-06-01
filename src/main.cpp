#include <Arduino.h>

int led[] = {32, 33, 25, 26};
bool ledState[] = {false, false, false, false}; // 用于跟踪LED状态

void setup()
{
    Serial.begin(115200);

    for (int i = 0; i < 4; i++)
    {
        pinMode(led[i], OUTPUT);
        digitalWrite(led[i], LOW); // 初始化为低电平，关闭LED
    }

    Serial.println("LED控制已启动，发送数字1-4切换对应LED的状态");
}

void loop()
{
    // 检查是否有数据可读
    if (Serial.available() > 0)
    {
        // 读取一个字节
        char cmd = Serial.read();

        // 根据接收到的数字切换对应LED的状态
        if (cmd >= '1' && cmd   <= '4')
        {
            int ledIndex = cmd - '1'; // 将字符转换为索引
            ledState[ledIndex] = !ledState[ledIndex]; // 切换LED状态
            digitalWrite(led[ledIndex], ledState[ledIndex]);
            Serial.print("LED ");
            Serial.print(ledIndex + 1);
            if(ledState[ledIndex])
            {
                Serial.println(" 已亮");
            }
            else
            {
                Serial.println(" 已灭");
            }
        }
        else
        {
            Serial.println("无效命令，请发送数字1-4");
        }
    }
}
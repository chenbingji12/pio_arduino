#include <Arduino.h>

class Mg90s{
    public:
        void attach(uint8_t pin, uint8_t channel);//将舵机连接到指定引脚和通道
        void writeangle(float degree);//将角度转换为占空比并写入通道
        void settargetangle(float targetdegree,float time);//设置目标角度和时间
        void updateangle(uint32_t currenttime);//根据时间更新角度

    private:
        uint8_t _channel = 0;
        uint8_t freq = 50;//频率为50hz
        uint8_t resolution = 14;//分辨率为14位
        float _time = 0;//目标角度达到所需时间
        float _targetdegree = 0;//目标角度
        uint32_t _starttime = 0;//开始时间
        float _startdegree = 0;//开始角度
        float _currentdegree = 0;//当前角度
};

void ServoInit();
void ServoTaskBegin();

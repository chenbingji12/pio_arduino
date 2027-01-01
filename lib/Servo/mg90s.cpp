#include "mg90s.h"
#include <math.h>

static SemaphoreHandle_t ServoMutex = nullptr;//舵机互斥锁

void Mg90s::attach(uint8_t pin, uint8_t channel) {
    ledcSetup(channel,freq,resolution);//设置通道的频率和分辨率
    _channel = channel;
    ledcAttachPin(pin,channel);//将通道与引脚关联
}

void Mg90s::writeangle(float degree) {
    degree=degree>180?180:degree<0?0:degree;//限制角度在0-180之间
    uint32_t us=500+(uint32_t)(degree/180.0f*2000.0f);//计算占空比对应的微秒数
    uint32_t duty=us*16384/20000;//将微秒数转换为占空比，16384是2的14次方，20000是20ms的微秒数
    ledcWrite(_channel,duty);//设置通道的占空比
}

void Mg90s::settargetangle(float targetdegree,float time) {
  xSemaphoreTake(ServoMutex, portMAX_DELAY);

    _startdegree=_currentdegree;
    _targetdegree=constrain(targetdegree, 0.0f, 180.0f);
    _time=time>0.0f?time:0.0f;
    _starttime=millis();

    if(_time==0.0f){
      Mg90s::writeangle(_targetdegree);
      _currentdegree=_targetdegree;
    }

  xSemaphoreGive(ServoMutex);
}

void Mg90s::updateangle(uint32_t currenttime) {
  xSemaphoreTake(ServoMutex, portMAX_DELAY);

  if(_time>0.0f){
        //相位
        float phase = (float)(currenttime - _starttime) / (float)_time;
        if(phase >= 1.0f){
          _currentdegree = _targetdegree;
        }
        phase = phase>1?1:phase<0?0:phase;//限制相位在0-1之间
        _currentdegree = _startdegree+(_targetdegree - _startdegree) * 
        phase*phase*phase*(6*phase*phase-15*phase+10);//三次贝塞尔曲线
        
        Mg90s::writeangle(_currentdegree);
      }
    xSemaphoreGive(ServoMutex);
  }

Mg90s mg90s[8];

void ServoInit()
{
    mg90s[0].attach(40,0);
    mg90s[1].attach(38,1);
    mg90s[2].attach(3,2);
    mg90s[3].attach(46,3);
    mg90s[4].attach(1,4);
    mg90s[5].attach(2,5);
    mg90s[6].attach(19,6);
    mg90s[7].attach(9,7);
}

TaskHandle_t ServoAngleUpdateTaskHandle = NULL;
TaskHandle_t ServoAngleSetTaskHandle = NULL;

void ServoAngleUpdateTask(void *pvParameters) {
  TickType_t last = xTaskGetTickCount();
  for (;;) {
    for(uint8_t i=0;i<8;i++)
    {
      mg90s[i].updateangle(millis());
    }
    vTaskDelayUntil(&last,pdMS_TO_TICKS(20));
  }
}

void ServoAngleSetTask(void *pvParameters) {
  for(;;){
    for(uint8_t i=0;i<8;i++)
    {
      mg90s[i].settargetangle(50,1000);
  }
  vTaskDelay(pdMS_TO_TICKS(1000));
    for(uint8_t i=0;i<8;i++)
    {
      mg90s[i].settargetangle(130,1000);
    }
  vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

void ServoTaskBegin()
{
  ServoMutex = xSemaphoreCreateMutex();

  xTaskCreatePinnedToCore(ServoAngleUpdateTask, "ServoAngleUpdateTask",
     2048, nullptr, 5, &ServoAngleUpdateTaskHandle,0);
  xTaskCreatePinnedToCore(ServoAngleSetTask, "ServoAngleSetTask",
     2048, nullptr, 1, &ServoAngleSetTaskHandle,0);
}

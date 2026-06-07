#include <ModbusRTU.h>

// 일반 아두이노용 모드버스 객체 생성
ModbusRTU mb;

// 가상 데이터 갱신용 타이머 변수
unsigned long lastUpdate = 0;
uint16_t counter = 0;

void setup() {
  // 아두이노 우노/나노의 기본 하드웨어 시리얼 (PC와 USB 연결 시 사용, 보드레이트 9600)
  Serial.begin(9600);
  
  // Modbus 객체에 시리얼 포트 연결
  mb.begin(&Serial);
  
  // 마스터 기기에서 호출할 현재 아두이노의 슬레이브 ID를 1번으로 설정
  mb.slave(1); 

  // 0번부터 10번까지 11개의 주소 공간 생성
  mb.addCoil(0, false, 11);
  mb.addIsts(0, false, 11);
  mb.addHreg(0, 0, 11);
  mb.addIreg(0, 0, 11);

  // 통신 테스트 확인을 위한 고정 기본값 설정
  mb.Hreg(0, 999);
  mb.Coil(0, true);
}

void loop() {
  // 모드버스 통신 수신 및 처리 루틴 (항상 최우선 실행)
  mb.task();
  yield();

  // 1초(1000ms)마다 센서 없이 아두이노가 스스로 가상 데이터를 갱신합니다.
  if (millis() - lastUpdate >= 1000) {
    lastUpdate = millis();
    counter++;

    for (int i = 0; i <= 10; i++) {
      // Input Register: 카운터 값을 활용한 가상 아날로그 데이터
      mb.Ireg(i, counter + (i * 10)); 
      
      // Discrete Input: 시간에 따라 변하는 가상 디지털 스위치 상태
      mb.Ists(i, (counter + i) % 2 == 0);
    }
  }
}
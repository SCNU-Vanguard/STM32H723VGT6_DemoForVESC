#ifndef MOTOR_VESC_H
#define MOTOR_VESC_H

#define VESC_CAN_ID 0x01 // VESC控制器ID,范围0~255

#include "fdcan.h"

// VESC的回传扩展帧HEADER包括：消息命令+控制器ID(类似于DJI电调的控制帧头+ID结构)，较低的8字节表示VESC的Controller_ID,其余高字节则表示不同消息类型的索引值
typedef enum
{
    CAN_MESSAGE_STATUES1 = 9,  // 0x09——rpm(4 bytes)、电流*10.0(2 bytes)、duty*1000.0(2 bytes)
    CAN_MESSAGE_STATUES2 = 14, // 0x0E——amp_hours*10000.0(4 bytes)、amp_hours_charged*10000.0(4 bytes)
    CAN_MESSAGE_STATUES3 = 15, // 0x0F——watt_hours*10000.0(4 bytes)、watt_hours_charged*10000.0(4 bytes)
    CAN_MESSAGE_STATUES4 = 16, // 0x10——temp_fet*10.0(2 bytes)、temp_motor*10.0(2 bytes)、current_in*10.0(2 bytes)、pid_pos_now*50.0(2 bytes)
    CAN_MESSAGE_STATUES5 = 27, // 0x1B——tacho_value(4 bytes)、v_in*10.0(2 bytes)、rec 0(2 bytes)
    CAN_MESSAGE_STATUES6 = 58  // 0x3A——ADC1(2 bytes)、ADC2(2 bytes)、ADC3(2 bytes)、PPM(2 bytes)
} vesc_can_receive_msg_command_e;
// VESC的控制扩展帧HEADER包括:INDEX命令+控制器ID,较低的8字节表示VESC的Controller_ID,其余高字节则表示不同消息类型的索引值(如下)
typedef enum
{
    CAN_SET_DUTY = 0,          // 设置占空比
    CAN_SET_CURRENT = 1,       // 设置电流
    CAN_SET_BRAKE_CURRENT = 2, // 设置刹车电流
    CAN_SET_RPM = 3,           // 设置转速
    CAN_SET_POSITION = 4,      // 设置位置
} vesc_can_transmit_msg_command_e;

typedef struct
{
    uint8_t id; // VESC控制器ID
    struct
    {
        int32_t rpm;     // 电机转速,单位rpm
        int16_t current; // 电机电流*10,单位0.1A
        int16_t duty;    // 占空比*1000,单位0.001
    } status1;
    struct
    {
        uint32_t amp_hours;         // 电流累积*10000,单位0.1Ah
        uint32_t amp_hours_charged; // 充电电流累积*10000,单位0.1Ah
    } status2;
    struct
    {
        uint32_t watt_hours;         // 功率累积*10000,单位0.1Wh
        uint32_t watt_hours_charged; // 充电功率累积*10000,单位0.1Wh
    } status3;
    struct
    {
        uint16_t temp_fet;    // FET温度*10,单位0.1℃
        uint16_t temp_motor;  // 电机温度*10,单位0.1℃
        uint16_t current_in;  // 输入电流*10,单位0.1A
        uint16_t pid_pos_now; // 当前PID位置*50,单位0.02°
    } status4;
    struct
    {
        uint32_t tacho_value; // 转速计数值
        uint16_t v_in;        // 输入电压*10,单位0.1V
        uint16_t rec_0;       // 保留字段
    } status5;
    struct
    {
        uint16_t adc1; // ADC1值
        uint16_t adc2; // ADC2值
        uint16_t adc3; // ADC3值
        uint16_t ppm;  // PPM值
    } status6;

} VESC_DataTypeDef;

extern VESC_DataTypeDef vesc_data;

uint8_t VESC_Init(void);
void VESC_CAN_Receive(VESC_DataTypeDef *vesc_data);
void VESC_CAN_Transmit(vesc_can_transmit_msg_command_e command, uint32_t data);

#endif /* MOTOR_VESC_H */
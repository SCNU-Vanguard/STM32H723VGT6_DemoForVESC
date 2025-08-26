#include "motor_vesc.h"
#include "fdcan.h"
FDCAN_RxHeaderTypeDef pRxHeader; // 接收头部信息
FDCAN_TxHeaderTypeDef pTxHeader;

VESC_DataTypeDef vesc_data;

uint8_t VESC_Init(void)
{
    HAL_FDCAN_Start(&hfdcan1);
    HAL_FDCAN_ActivateNotification(&hfdcan1, FDCAN_IT_RX_FIFO0_NEW_MESSAGE, 0);
}

void VESC_CAN_Receive(VESC_DataTypeDef *vesc_data)
{
    static uint8_t rx_data[8] = {0}; // 数据帧信息
    HAL_FDCAN_GetRxMessage(&hfdcan1, FDCAN_RX_FIFO0, &pRxHeader, rx_data);
    if ((pRxHeader.Identifier & 0xFF) == VESC_CAN_ID)
    {

        switch ((pRxHeader.Identifier & 0x1FFFFF00) >> 8)
        {
        case CAN_MESSAGE_STATUES1:
            // 处理状态1消息
            vesc_data->status1.rpm = (int32_t)(rx_data[0] << 24 | rx_data[1] << 16 | rx_data[2] << 8 | rx_data[3]);
            vesc_data->status1.current = (int16_t)(rx_data[4] << 8 | rx_data[5]);
            vesc_data->status1.duty = (int16_t)(rx_data[6] << 8 | rx_data[7]);
            break;
        case CAN_MESSAGE_STATUES2:
            // 处理状态2消息
            vesc_data->status2.amp_hours = (uint32_t)(rx_data[0] << 24 | rx_data[1] << 16 | rx_data[2] << 8 | rx_data[3]);
            vesc_data->status2.amp_hours_charged = (uint32_t)(rx_data[4] << 24 | rx_data[5] << 16 | rx_data[6] << 8 | rx_data[7]);
            break;
        case CAN_MESSAGE_STATUES3:
            // 处理状态3消息
            vesc_data->status3.watt_hours = (uint32_t)(rx_data[0] << 24 | rx_data[1] << 16 | rx_data[2] << 8 | rx_data[3]);
            vesc_data->status3.watt_hours_charged = (uint32_t)(rx_data[4] << 24 | rx_data[5] << 16 | rx_data[6] << 8 | rx_data[7]);
            break;
        case CAN_MESSAGE_STATUES4:
            // 处理状态4消息
            vesc_data->status4.temp_fet = (uint16_t)(rx_data[0] << 8 | rx_data[1]);
            vesc_data->status4.temp_motor = (uint16_t)(rx_data[2] << 8 | rx_data[3]);
            vesc_data->status4.current_in = (uint16_t)(rx_data[4] << 8 | rx_data[5]);
            vesc_data->status4.pid_pos_now = (uint16_t)(rx_data[6] << 8 | rx_data[7]);
            break;
        case CAN_MESSAGE_STATUES5:
            // 处理状态5消息
            vesc_data->status5.tacho_value = (uint32_t)(rx_data[0] << 24 | rx_data[1] << 16 | rx_data[2] << 8 | rx_data[3]);
            vesc_data->status5.v_in = (uint16_t)(rx_data[4] << 8 | rx_data[5]);
            vesc_data->status5.rec_0 = (uint16_t)(rx_data[6] << 8 | rx_data[7]);
            break;
        case CAN_MESSAGE_STATUES6:
            // 处理状态6消息
            vesc_data->status6.adc1 = (uint16_t)(rx_data[0] << 8 | rx_data[1]);
            vesc_data->status6.adc2 = (uint16_t)(rx_data[2] << 8 | rx_data[3]);
            vesc_data->status6.adc3 = (uint16_t)(rx_data[4] << 8 | rx_data[5]);
            vesc_data->status6.ppm = (uint16_t)(rx_data[6] << 8 | rx_data[7]);
            break;
        default:
            break;
        }
    }
}

void VESC_CAN_Transmit(vesc_can_transmit_msg_command_e command, uint32_t data)
{
    uint8_t tx_data[4] = {0};
    tx_data[0] = (data >> 24) & 0xFF;
    tx_data[1] = (data >> 16) & 0xFF;
    tx_data[2] = (data >> 8) & 0xFF;
    tx_data[3] = data & 0xFF;
    pTxHeader.FDFormat = FDCAN_CLASSIC_CAN;                       // 发送模式 经典模式
    pTxHeader.TxFrameType = FDCAN_DATA_FRAME;                     // 数据帧
    pTxHeader.IdType = FDCAN_EXTENDED_ID;                         // 扩展帧ID
    pTxHeader.MessageMarker = 0;                                  // 用FIFO0作为发送FIFO
    pTxHeader.BitRateSwitch = FDCAN_BRS_OFF;                      // 波特率切换为失能
    pTxHeader.ErrorStateIndicator = FDCAN_ESI_ACTIVE;             //
    pTxHeader.TxEventFifoControl = FDCAN_NO_TX_EVENTS;            //
    pTxHeader.Identifier = (command << 8) | VESC_CAN_ID;          // 低8位ID+其余位命令
    pTxHeader.DataLength = FDCAN_DLC_BYTES_4;                     // 数据长度为4
    HAL_FDCAN_AddMessageToTxFifoQ(&hfdcan1, &pTxHeader, tx_data); // 添加消息到发送FIFO
}
#include "globaldata.h"

uint8_t  nUartRxBuffer[UART_RX_BUF_SIZE];
uint16_t nUartRxBufHead;
uint16_t nUartRxBufTail;
int16_t  nUartRxLengthTemp;

uint8_t gnUartRxDataBuffer[UARTRXSIZE];
uint8_t gnIndex;
uint8_t gnUartRxRecDoneFlag;

uint16_t gnUTCms;
uint16_t gnSignal;
uint8_t QS_flag;
uint16_t gnBMP;
QString stage("Checking");

uint16_t gnLatchCnt;

QVector<double> gvSignalShow;
QVector<double> gvSignal;
QVector<float> gvBMPShow;
QVector<float> gvBMP;

uint8_t stop_flag;
uint16_t gnRunLedCnt;
uint8_t history_clk;
uint16_t store_cnt = 0;
uint16_t draw_cnt = 0;
uint8_t stage_num = 0;

SleepStageClassifier classifier("E:/undergraduate_design/BlueTooth_software/ble_model_HC05/sleep_stage_model.pt");


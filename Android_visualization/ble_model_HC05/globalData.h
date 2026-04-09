#ifndef GLOBALDATA_H
#define GLOBALDATA_H

#include <stdint.h>
#include <QByteArray>
#include <QVector>
#include <QFile>
#include <model.h>


#define	UART_RX_BUF_SIZE			256

extern uint8_t  nUartRxBuffer[UART_RX_BUF_SIZE];
extern uint16_t nUartRxBufHead;
extern uint16_t nUartRxBufTail;
extern int16_t  nUartRxLengthTemp;

#define	UARTRXSIZE			7
extern uint8_t gnUartRxDataBuffer[UARTRXSIZE];
extern uint8_t gnIndex;
extern uint8_t gnUartRxRecDoneFlag;

extern uint16_t gnUTCms;
extern uint16_t gnSignal;
extern uint8_t QS_flag;
extern uint16_t gnBMP;
extern QString stage;

extern uint16_t gnLatchCnt;

extern QVector<float> gvBMP;
extern QVector<double> gvSignal;
extern QVector<float> gvBMPShow;
extern QVector<double> gvSignalShow;

extern uint8_t stop_flag;
extern uint16_t gnRunLedCnt;
extern uint8_t history_clk;
extern uint16_t store_cnt;
extern uint16_t draw_cnt;
extern uint8_t stage_num;

extern SleepStageClassifier classifier;
#endif // GLOBALDATA_H

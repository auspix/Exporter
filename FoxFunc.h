#ifndef __FOXFUNC_H_INCLUDE
#define __FOXFUNC_H_INCLUDE
 
#ifdef __cplusplus
extern "C"
{
#endif //__cplusplus
////////////////////////////////////////////////////
// 数据类型
////////////////////////////////////////////////////
enum DATA_TYPE
{
 TICK_DATA=2,    // 逐笔成交
 MIN1_DATA,      // 1分钟线
 MIN5_DATA,      // 5分钟线     
 MIN15_DATA,     // 15分钟线
 MIN30_DATA,     // 30分钟线
 MIN60_DATA,     // 60分钟线
 DAY_DATA,       // 日线
 WEEK_DATA,      // 周线
 MONTH_DATA,     // 月线
 YEAR_DATA,      // 年线
 MULTIDAY_DATA,  // 多日线
 MULTIMIN_DATA,  // 多分钟线
 MULTISEC_DATA   // 多秒线
};
////////////////////////////////////////////////////
// 股票数据结构
////////////////////////////////////////////////////
typedef struct tagSTKDATA 
{
 time_t m_time;   // 时间,UTC
 float m_fOpen;   // 开盘
 float m_fHigh;   // 最高
 float m_fLow;    // 最低
 float m_fClose;  // 收盘
 float m_fVolume; // 成交量(股)
 float m_fAmount; // 成交额(元)/手数(未平仓合约在之前有效)
 WORD m_wAdvance; // 上涨家数(指数时有效)
 WORD m_wDecline; // 下跌家数(指数时有效)
} STKDATA;
////////////////////////////////////////////////////
// 数据扩展,包含逐笔成交数据的买卖五档信息
////////////////////////////////////////////////////
typedef union tagSTKDATAEx
{
 struct
 {
  float m_fBuyPrice[3];  // 买1--买3档
  float m_fBuyVol[3];    // 买1--买3档
  float m_fSellPrice[3]; // 卖1--卖3档 
  float m_fSellVol[3];   // 卖1--卖3档
  DWORD m_dwToken;       // 成交编号
 };
 float m_fDataEx[13];
} STKDATAEx;
////////////////////////////////////////////////////
// 除权数据
////////////////////////////////////////////////////
typedef struct tagSPLITDATA 
{
 time_t m_time;   // 时间,UTC
 float m_fHg;     // 送股
 float m_fPg;     // 配股
 float m_fPgj;    // 配股价
 float m_fHl;     // 分红
} SPLITDATA;

////////////////////////////////////////////////////
////////////////////////////////////////////////////
// 计算参数结构
////////////////////////////////////////////////////
typedef struct tagCALCPARAM
{
 union
 {
  const float* m_pfParam;    // 数组参数指向一个数组的内存 
  const float  m_fParam;     // 数值参数 
 };
 const int   m_nParamStart;  // 数组参数有效的起始位置
}CALCPARAM;

////////////////////////////////////////////////////
// 计算接口信息数据结构
////////////////////////////////////////////////////
typedef struct tagCALCINFO
{
 const DWORD   m_dwSize;     // 结构体大小
 const DWORD   m_dwVersion;  // 计算引擎版本(V2.10 : 0x210)
 const DWORD   m_dwSerial;   // 计算界面的序号
 const char*   m_strStkLabel; // 股票标签
 const BOOL   m_bIndex;      // 是指数
 const int   m_nNumData;     // 数据个数(pData,pDataEx,pResultBuf共同个数)
 const STKDATA*  m_pData;    // 股票数据,注意:当m_nNumData==0时为 NULL
 const STKDATAEx* m_pDataEx; // 数据扩展,逐笔成交时使用,注意:可能为 NULL
 const int   m_nParam1Start; // 参数1的有效起始位置
 const float*  m_pfParam1;   // 计算参数1 
 const float*  m_pfParam2;   // 计算参数2
 const float*  m_pfParam3;   // 计算参数3
 const float*  m_pfParam4;   // 计算参数3
 float*    m_pResultBuf;    // 计算结果缓冲
 const DWORD   m_dataType;   // 数据类型
 const float*  m_pfFinData;  // 财务数据
 // 以下为预留字段,将来可能使用
 // 目前为可供拓展师使用
 const DWORD   m_dwReserved;   // 预留
 const int   m_nNumParam;    // 计算参数个数
 const CALCPARAM* m_pCalcParam; // 计算参数数组
 const DWORD   m_dwReservedEx[4]; // 预留
 char*    m_strStkName;     // 股票名称
 SPLITDATA*   m_pSplitData;  // 除权数据
 int     m_nNumSplitData;  // 除权数据
} CALCINFO;

////////////////////////////////////////////////////
__declspec(dllexport) int WINAPI EXPORT(CALCINFO* pData);

#ifdef __cplusplus
}
#endif //__cplusplus

#endif //__FOXFUNC_H_INCLUDE

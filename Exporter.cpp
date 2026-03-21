#define WIN32_LEAN_AND_MEAN
#define WIN32
#define _DEBUG
#define EXPORTER_EXPORTS
#define _WINDOWS
#define _USRDLL
#define _USE_32BIT_TIME_T

// Exporter.cpp
// -----------------
// Simple DLL export function for 飞狐交易师 (or compatible host).
// need x86 build
// var_export:="Exporter@export";
// Put the Exporter.dll into 飞狐交易师目录 FmlDLL
// 添加var_export:="Exporter@export";
// 文件会被导出到 C:\temp\export 目录下,文件名格式为 股票标签_周期.txt,例如000001_30m.txt


#include <windows.h>
#include "stdafx.h"
#include "FoxFunc.h" 
#include <fstream>
#include <ctime>

__declspec(dllexport) int WINAPI EXPORT(CALCINFO* pData)
{
	if (pData->m_pfParam1 ==NULL){ 
		int prtype=pData->m_dataType ;
		int mins = 30;
		switch(prtype)
		{
		case MIN1_DATA: //1
			mins = 1;
			break;
		case MIN5_DATA: //5
			mins = 5;
			break;
		case MIN15_DATA: //15
			mins = 15;
			break;
		case MIN30_DATA: //30
			mins = 30;;
			break;
		case MIN60_DATA:// 60
			mins = 60;;
			break;
		case DAY_DATA: //day
			mins = 240;
			break;
		case WEEK_DATA: //week
			mins=1200; 
			break;
		case MONTH_DATA:
			mins=4800;
			break;
		case YEAR_DATA:
			mins=4800*12;
			break;
		default: 
			mins = 30;
		} 

		const char* exportDir = "C:\\temp\\export";
		CreateDirectoryA(exportDir, NULL);  // 确保目录存在

		char filename[260];  // 加大缓冲，防止溢出
		sprintf_s(filename, sizeof(filename), "%s\\%s_%dm.txt", exportDir, pData->m_strStkLabel, mins);

		// 调试输出完整路径
		OutputDebugStringA("完整导出路径: ");
		OutputDebugStringA(filename);
		OutputDebugStringA("\n");
		
		std::ofstream out(filename);
		out.setf(std::ios::fixed);
		out.precision(3);
		tm tmptm;
		for(int i=0;i<pData->m_nNumData;i++){
			localtime_s(&tmptm,&pData->m_pData[i].m_time);
			char timestr[100];
			if(mins<240)
				sprintf_s(timestr,100,"%04d%02d%02d,%02d:%02d",tmptm.tm_year+1900,tmptm.tm_mon+1,tmptm.tm_mday,tmptm.tm_hour,tmptm.tm_min);
			else
				sprintf_s(timestr,100,"%04d%02d%02d",tmptm.tm_year+1900,tmptm.tm_mon+1,tmptm.tm_mday);
			out<<pData->m_strStkLabel <<","<<timestr<<","<<pData->m_pData[i].m_fOpen<<","<<pData->m_pData[i].m_fHigh<<","<<
                                pData->m_pData[i].m_fLow<<","<<pData->m_pData[i].m_fClose<<","<<pData->m_pData[i].m_fVolume<<","<<pData->m_pData[i].m_fAmount<<"\n";
		}
		out.flush();
		out.close();
		return 1;
	}
	return -1;
}




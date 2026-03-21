#include "pch.h"
#include "stdafx.h"
#include "FoxFunc.h" 
#include <fstream>
#include <ctime>
using namespace std;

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

		// ensure export directory exists (adjust path as you want)
		const char* exportDir = "C:\\temp\\export";
		CreateDirectoryA(exportDir, NULL);

		char filename[100];
		sprintf_s(filename,100,"%s\\%s_%dm%s","C:\\temp\\export",pData->m_strStkLabel,mins,".txt");
		//可用DebugView工具查看输出的调试信息，确认文件路径和名称是否正确
		OutputDebugStringA(filename);
		
		ofstream out(filename);
		out.setf(ios::fixed);
		out.precision(3);
		for(int i=0;i<pData->m_nNumData;i++){
			// 在 for 循环开头加（包含 <cstdio> 和 <cstdint> 如果需要）
			char debug[128];
			sprintf_s(debug, sizeof(debug), "条目 %d: 原始 m_time = %lld (0x%llX)\n", i, (long long)pData->m_pData[i].m_time, (long long)pData->m_pData[i].m_time);
			OutputDebugStringA(debug);

			struct tm tmptm;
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




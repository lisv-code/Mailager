#pragma once
#include <sstream>
#include <unordered_map>
#include <LisCommon/EventDispBase.h>
#include <LisCommon/Logger.h>
#include <LisCommon/ThreadTaskMgr.h>

class ExtResProvider; // forward declaration

enum class ExtResProvider_EventType { DownloadFinished };
struct ExtResProvider_EventData_DownloadFinished { const char* Url; int Result; };
union ExtResProvider_EventData {
	void* Reserved;
	ExtResProvider_EventData_DownloadFinished DownloadInfo;
	ExtResProvider_EventData(ExtResProvider_EventData_DownloadFinished grp_info) : DownloadInfo(grp_info) { }
};
typedef EventDispatcherBase<ExtResProvider, ExtResProvider_EventType, const ExtResProvider_EventData&> ExtResProcider_EvtDisp;

class ExtResProvider : public ExtResProcider_EvtDisp
{
public:
	enum DataGetType {
		dgtPeekCache = 0, dgtStartDownload = 1, dgtWaitForResult = 2,
		dgtDownloadNow = dgtStartDownload | dgtWaitForResult
	};

	ExtResProvider();
	~ExtResProvider();

	static ExtResProvider* GetInstance();

	bool StartDownload(const char* url);
	bool GetResourceData(const char* url, std::istream** data, DataGetType get_type);

private:
	LisLog::ILogger* logger = LisLog::Logger::GetInstance();
	LisThread::ThreadTaskMgr taskMgr;

	typedef std::string ExtResId;
	struct ExtResItem {
		std::stringstream Data;
		bool IsDataAvailable() { return Data.rdbuf()->in_avail(); }
	};
	std::unordered_map<std::string, ExtResItem*> extResItems;

	ExtResItem* GetResItem(const ExtResId& res_id, bool auto_create);

	void TaskFinCallback(const LisThread::TaskId task_id, const LisThread::TaskProcResult proc_result);
	LisThread::TaskFinCallback taskFinCallbackRef = nullptr;
	LisThread::TaskFinCallback GetTaskFinCallback();

	struct ResourceDownloadProcPrm
	{
		ExtResProvider* Manager;
		std::string Url;
	};
	static LisThread::TaskProcResult ResourceDownloadProc(
		LisThread::TaskProcCtrl* proc_ctrl, LisThread::TaskWorkData work_data);
};

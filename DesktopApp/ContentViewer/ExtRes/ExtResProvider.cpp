#include "ExtResProvider.h"
#include "../../../CoreAppLib/AppResCodes.h"
#include "../../../CoreNetLib/NetClient.h"

#define Log_Scope "ExtResPrv"

namespace ExtResProvider_Imp
{
	const int TaskWaitFinishMs = 20000; // 20 seconds
	const int DownloadAttemptDelayMs = 6000;

	const int TransferTimeoutMs = 16000; // 16 seconds
}
using namespace ExtResProvider_Imp;
using namespace LisLog;

static ExtResProvider* ExtResProvider_Singleton = nullptr; // Global singleton

ExtResProvider::ExtResProvider() : taskMgr(true) { }

ExtResProvider::~ExtResProvider()
{
	for (auto& item : extResItems) { delete item.second; }
}

ExtResProvider* ExtResProvider::GetInstance()
{
	if (!ExtResProvider_Singleton) ExtResProvider_Singleton = new ExtResProvider;
	return ExtResProvider_Singleton;
}

bool ExtResProvider::StartDownload(const char* url)
{
	auto res_item = GetResItem(url, true); // If not exists yet, is created now
	if (!res_item) return false; // Unlikely to happen, but potential failure if lack of free memory
	if (res_item->IsDataAvailable()) return true; // Looks like it's already downloaded

	auto task_status = taskMgr.GetTaskStatus(url);
	bool is_start_needed = LisThread::TaskProcStatus::tpsNone == task_status;
	if (!is_start_needed && (LisThread::TaskProcStatus::tpsFinished == task_status)) {
		auto fin_time = taskMgr.GetTaskTime(url, LisThread::TimeValueType::tvtFinish);
		if (LisThread::TimeValue_Empty == fin_time) {
			is_start_needed = !res_item->IsDataAvailable(); // Possible became available since previous check
		} else {
			auto time_delta = std::chrono::system_clock::now() - fin_time;
			is_start_needed = time_delta >= std::chrono::milliseconds(DownloadAttemptDelayMs);
		}
	}
	if (is_start_needed) {
		auto proc = std::bind(&ExtResProvider::ResourceDownloadProc, std::placeholders::_1, std::placeholders::_2);
		auto data = new ResourceDownloadProcPrm{ this, url }; // Destroyed by the caller
		auto result = taskMgr.StartTask(url, proc, data, GetTaskFinCallback());
		if (result)
			logger->LogFmt(llInfo, Log_Scope " download: %s", url);
		else
			logger->LogFmt(llError, Log_Scope " download start failed: %s", url);
		return true;
	} else if (LisThread::TaskProcStatus::tpsProcessing == task_status || res_item->IsDataAvailable()) {
		return true;
	}
	return false;
}

bool ExtResProvider::GetResourceData(const char* url, std::istream** data, DataGetType get_type)
{
	auto res_item = GetResItem(url, get_type > dgtPeekCache);
	if (res_item) {
		if (!res_item->IsDataAvailable()) {
			if (dgtStartDownload & get_type) StartDownload(url);
			if (dgtWaitForResult & get_type) taskMgr.WaitTask(url, TaskWaitFinishMs);
		}
		if (res_item->IsDataAvailable()) {
			if (data) *data = static_cast<std::istream*>(&res_item->Data);
			return true;
		}
	}
	return false;
}

ExtResProvider::ExtResItem* ExtResProvider::GetResItem(const ExtResId& res_id, bool auto_create)
{
	ExtResItem* result = nullptr;
	const auto it = extResItems.find(res_id);
	if (it == extResItems.end()) {
		if (auto_create) {
			auto acc_data = new ExtResItem{};
			auto item = extResItems.insert(std::make_pair(res_id, acc_data));
			result = (*item.first).second;
		}
	} else {
		result = (*it).second;
	}
	return result;
}

void ExtResProvider::TaskFinCallback(const LisThread::TaskId task_id, const LisThread::TaskProcResult proc_result)
{
	ExtResProvider_EventData_DownloadFinished evt_prm{ task_id.c_str(), proc_result };
	RaiseEvent(ExtResProvider_EventType::DownloadFinished, evt_prm);
}

LisThread::TaskFinCallback ExtResProvider::GetTaskFinCallback()
{
	if (!taskFinCallbackRef)
		taskFinCallbackRef = std::bind(&ExtResProvider::TaskFinCallback, this,
			std::placeholders::_1, std::placeholders::_2);
	return taskFinCallbackRef;
}

LisThread::TaskProcResult ExtResProvider::ResourceDownloadProc(
	LisThread::TaskProcCtrl* proc_ctrl, LisThread::TaskWorkData work_data)
{
	auto prm = static_cast<ResourceDownloadProcPrm*>(work_data);
	auto mgr = prm->Manager;
	std::string url(prm->Url);
	delete prm;

	std::stringstream stm(std::ios::in | std::ios::out | std::ios::binary);
	NetClient net_client;
	net_client.SetDefaultTimeout(TransferTimeoutMs);
	int result = ResCode_OfNetLib(net_client.Exec(stm, url.c_str(), nullptr));
	if ((result _Is_Ok_ResCode) && stm.fail())
		result = Error_File_DataOperation;
	if (result _Is_Ok_ResCode) {
		auto res_item = mgr->GetResItem(url, false);
		if (res_item) res_item->Data.swap(stm);
		else result = Error_Gen_ItemNotFound;
	}
	return static_cast<LisThread::TaskProcResult>(result);
}

#include "ExtResMgr.h"
#include "../../../CoreAppLib/AppResCodes.h"

#define Log_Scope "ExtResMgr"

#define ExtResDownloadState_Disabled -1

#define ExtResItemStatus_Failed -1
#define ExtResItemStatus_None 0
#define ExtResItemStatus_Success 1

using namespace LisLog;

ExtResMgr::ExtResMgr() : isDownloadEnabled(false)
{
	provSubHandle = ExtResProvider::GetInstance()->EventSubscribeScoped(
		ExtResProvider_EventType::DownloadFinished,
		std::bind(&ExtResMgr::ExtResPrv_EventHandler, this, std::placeholders::_1, std::placeholders::_2));
}

bool ExtResMgr::CheckResource(const char* url)
{
	return ExtResProvider::GetInstance()->GetResourceData(url, nullptr, ExtResProvider::dgtWaitForResult);
}

void ExtResMgr::AddResource(const char* url)
{
	std::lock_guard<std::mutex> res_lock(resSync);
	resItems.emplace_back(url, ExtResItemStatus_None);
	if (isDownloadEnabled)
		ExtResProvider::GetInstance()->StartDownload(url);
}

void ExtResMgr::ClearResources()
{
	std::lock_guard<std::mutex> res_lock(resSync);
	resItems.clear();
}

size_t ExtResMgr::GetResourceCount(bool all_statuses)
{
	std::lock_guard<std::mutex> res_lock(resSync);
	if (all_statuses)
		return resItems.size();
	size_t result = 0;
	for (const auto& res_item : resItems) {
		if (res_item.Status != ExtResItemStatus_Success) ++result;
	}
	return result;
}

int ExtResMgr::GetDownloadState()
{
	return isDownloadEnabled ? 0 : ExtResDownloadState_Disabled;
}

int ExtResMgr::SetDownloadState(bool is_enabled)
{
	isDownloadEnabled = is_enabled;
	if (isDownloadEnabled) {
		int result = 0;
		std::lock_guard<std::mutex> res_lock(resSync);
		logger->LogFmt(llInfo, Log_Scope " starting download, %i resource(s)...", (int)resItems.size());
		for (auto& res_item : resItems)
			if (ExtResProvider::GetInstance()->StartDownload(res_item.Url.c_str())) {
				res_item.Status = ExtResItemStatus_None;
				++result;
			} else
				res_item.Status = ExtResItemStatus_Failed;
		return result;
	} else
		return ExtResDownloadState_Disabled;
}

int ExtResMgr::ExtResPrv_EventHandler(const ExtResProvider* ext_res_prv, const ExtResProvider::EventInfo& evt_info)
{
	if (evt_info.type != ExtResProvider_EventType::DownloadFinished) return 0;

	std::lock_guard<std::mutex> res_lock(resSync);
	int unfinished_count = resItems.size();
	bool is_item_found = false;
	for (auto& res_item : resItems) {
		if (!is_item_found && (res_item.Url == evt_info.data.DownloadInfo.Url)) {
			is_item_found = true;
			res_item.Status = evt_info.data.DownloadInfo.Result _Is_Ok_ResCode
				? ExtResItemStatus_Success : ExtResItemStatus_Failed;
		}
		if (res_item.Status != ExtResItemStatus_None)
			--unfinished_count;
	}
	if (unfinished_count <= 0) {
		logger->LogTxt(llInfo, Log_Scope " download finished.");
		// TODO: notify parent the download finished
	}
	return 0;
}

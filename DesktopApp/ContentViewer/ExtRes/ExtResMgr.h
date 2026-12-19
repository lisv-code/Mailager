#pragma once
#include <deque>
#include <mutex>
#include <string>
#include <LisCommon/EventDispBase.h>
#include <LisCommon/Logger.h>
#include "ExtResProvider.h"

class ExtResMgr
{
public:
	ExtResMgr();

	bool CheckResource(const char* url);
	void AddResource(const char* url);
	void ClearResources();
	size_t GetResourceCount(bool all_statuses);

	int GetDownloadState();
	int SetDownloadState(bool is_enabled);

private:
	LisLog::ILogger* logger = LisLog::Logger::GetInstance();
	ExtResProvider::EventSubscriptionHandle provSubHandle;
	std::mutex resSync;
	struct ResItem {
		std::string Url; int Status;
		ResItem(const char* url, int status) : Url(url), Status(status) { }
	};
	std::deque<ResItem> resItems;
	bool isDownloadEnabled;

	int ExtResPrv_EventHandler(const ExtResProvider* ext_res_prv, const ExtResProvider::EventInfo& evt_info);
};

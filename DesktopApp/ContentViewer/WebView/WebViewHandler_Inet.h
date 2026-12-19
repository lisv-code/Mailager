#pragma once
#include <functional>
#include <wx/webview.h>
#include <LisCommon/Logger.h>

class WebViewHandler_Inet : public wxWebViewHandler
{
public:
	typedef std::function<void(const char* url)> QueryCallback;

	WebViewHandler_Inet(const wxString& scheme, QueryCallback ext_res_qry_callback);
	virtual wxFSFile* GetFile(const wxString& uri) override;

private:
	LisLog::ILogger* logger = LisLog::Logger::GetInstance();
	QueryCallback extResQryCallback;
};

#pragma once
#include <wx/webview.h>
#include <LisCommon/Logger.h>

class WebViewHandler_Null : public wxWebViewHandler
{
public:
	WebViewHandler_Null(const wxString& scheme);
	virtual wxFSFile* GetFile(const wxString& uri) override;

private:
	LisLog::ILogger* logger = LisLog::Logger::GetInstance();
};

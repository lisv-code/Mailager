#pragma once
#include <string>
#include <unordered_map>
#include <wx/webview.h>
#include <LisCommon/Logger.h>
#include "../ContentViewer.h"
#include "../ExtRes/ExtResMgr.h"

class WebContentViewer : public ContentViewer
{
public:
	WebContentViewer();
	virtual ~WebContentViewer() override;

	virtual wxWindow* InitView(wxWindow* parent, wxWindow* container) override;
	virtual bool SetEmbeddedContentDataProvider(ContentDataProvider proc) override;
	virtual bool SetContent(const wxChar* content, bool load_ext_res) override;
	virtual bool ReloadContent() override;

	virtual size_t GetExternalResourcesCount() override;
	virtual int GetExternalResourcesDownloadState() override;
	virtual int EnableExternalResourcesDownload() override;

private:
	LisLog::ILogger* logger = LisLog::Logger::GetInstance();
	ExtResMgr extResMgr;
	wxWebView* viewCtrl;

	void OpenUrl(const wxString& url);

	void OnWebViewLoaded(wxWebViewEvent& event);
	void OnWebViewError(wxWebViewEvent& event);
	void OnWebViewNavigating(wxWebViewEvent& event);
	void OnWebViewNewWindow(wxWebViewEvent& event);
};

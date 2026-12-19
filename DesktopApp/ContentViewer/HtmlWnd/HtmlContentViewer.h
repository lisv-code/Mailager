#pragma once
#include "../ContentViewer.h"
#include <wx/html/htmlwin.h>
#include <LisCommon/Logger.h>
#include "../ExtRes/ExtResMgr.h"

class HtmlContentViewer : public ContentViewer
{
public:
	HtmlContentViewer();
	virtual ~HtmlContentViewer() override;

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
	wxHtmlWindow* viewCtrl;
	wxString contentCache;
	std::string cidSchemePrefix;
	wxFileSystemHandler* cidHandler;
};

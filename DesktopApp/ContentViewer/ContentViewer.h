#pragma once
#include <istream>
#include <wx/window.h>

class ContentViewer
{
public:
	struct ContentData { std::string type; std::istream* data; };
	typedef std::function<ContentData(const wxChar* id)> ContentDataProvider;

	virtual ~ContentViewer() { };

	virtual wxWindow* InitView(wxWindow* parent, wxWindow* container) = 0;
	virtual bool SetEmbeddedContentDataProvider(ContentDataProvider proc) { return false; }
	virtual bool SetContent(const wxChar* content, bool load_ext_res) = 0;
	virtual bool ReloadContent() = 0;

	virtual size_t GetExternalResourcesCount() = 0; // Number of external resources to download (not cached)
	virtual int GetExternalResourcesDownloadState() = 0;
	virtual int EnableExternalResourcesDownload() = 0;
};

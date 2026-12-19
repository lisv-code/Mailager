#include "HtmlContentViewer.h"
#include <LisCommon/StrUtils.h>
#include "../../../wxWidgetsX/fs_data.h"
#include "../ExtRes/ExtResProvider.h"
#include "../UrlScheme/UrlSchemeHandler_Cid.h"
#include "../UrlScheme/UrlSchemeHandler_Inet.h"
#include "HtmlViewWindow.h"

namespace HtmlContentViewer_Imp
{
	HtmlViewWindow* get_wnd(void* ctrl) { return static_cast<HtmlViewWindow*>(ctrl); }
}
using namespace HtmlContentViewer_Imp;

HtmlContentViewer::HtmlContentViewer()
{
	viewCtrl = nullptr;
	cidHandler = nullptr;

	// The prefix is used to separate contexts (data requests) of the different viewer instances
	// to handle CID scheme only for particular instance with corresponding ContentDataProvider.
	// Scheme name must start with an "alpha" symbol, may contain alphanumeric and '.', '+', '-'.
	cidSchemePrefix += "X";
	cidSchemePrefix += (char*)LisStr::CIntToStr((int64_t)this, 36);
	cidSchemePrefix += "-";
}

HtmlContentViewer::~HtmlContentViewer()
{
	if (viewCtrl) {
		delete viewCtrl;
		viewCtrl = nullptr;
	}
	if (cidHandler) {
		wxFileSystem::RemoveHandler(cidHandler);
		delete cidHandler;
	}
}

wxWindow* HtmlContentViewer::InitView(wxWindow* parent, wxWindow* container)
{
	static bool is_1st_init = true;
	if (is_1st_init) {
		wxFileSystem::AddHandler(new wxDataSchemeFSHandler);
		wxFileSystem::AddHandler(new UrlSchemeHandler_Inet);
		is_1st_init = false;
	}

	if (!viewCtrl) {
		viewCtrl = new HtmlViewWindow(container, wxID_ANY, cidSchemePrefix.c_str(), &extResMgr);
	}
	return viewCtrl;
}

bool HtmlContentViewer::SetEmbeddedContentDataProvider(ContentViewer::ContentDataProvider proc)
{
	if (cidHandler) {
		wxFileSystem::RemoveHandler(cidHandler);
		delete cidHandler;
	}
	cidHandler = new UrlSchemeHandler_Cid(proc, cidSchemePrefix.c_str());
	wxFileSystem::AddHandler(cidHandler);
	return true;
}

bool HtmlContentViewer::SetContent(const wxChar* content, bool load_ext_res)
{
	extResMgr.ClearResources();
	extResMgr.SetDownloadState(load_ext_res);
	contentCache = content;
	if (viewCtrl) {
		return viewCtrl->SetPage(content);
	} else return false;
}

bool HtmlContentViewer::ReloadContent()
{
	if (viewCtrl) {
		return viewCtrl->SetPage(contentCache);
	} else return false;
}

size_t HtmlContentViewer::GetExternalResourcesCount()
{
	return extResMgr.GetResourceCount(false);
}

int HtmlContentViewer::GetExternalResourcesDownloadState()
{
	return extResMgr.GetDownloadState();
}

int HtmlContentViewer::EnableExternalResourcesDownload()
{
	return extResMgr.SetDownloadState(true);
}

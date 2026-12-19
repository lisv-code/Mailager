#pragma once
#include <deque>
#include <wx/html/htmlwin.h>
#include <LisCommon/Logger.h>
#include "../ExtRes/ExtResMgr.h"

struct HtmlViewStatus
{
	std::deque<wxString> ExternalImages;
	void Clear() { ExternalImages.clear(); }
};

class HtmlViewWindow : public wxHtmlWindow
{
public:
	HtmlViewWindow(wxWindow* parent, wxWindowID id, const char* cid_scheme_prefix, ExtResMgr* ext_res_mgr);
	virtual void OnLinkClicked(const wxHtmlLinkInfo& link) override;
	virtual wxHtmlOpeningStatus OnOpeningURL(
		wxHtmlURLType type, const wxString& url, wxString* redirect) const override;

private:
	LisLog::ILogger* logger = LisLog::Logger::GetInstance();
	wxString cidSchemePrefix;
	ExtResMgr* extResMgr;
};

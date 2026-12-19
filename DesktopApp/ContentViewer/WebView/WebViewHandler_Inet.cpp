#include "WebViewHandler_Inet.h"
#include "../ExtRes/ExtResHelper.h"
#include "../UrlScheme/UrlSchemeHandler_Inet.h"

namespace WebViewHandler_Inet_Imp
{
#define LogScope "WebView_Inet"
}
using namespace WebViewHandler_Inet_Imp;

WebViewHandler_Inet::WebViewHandler_Inet(const wxString& scheme, QueryCallback ext_res_qry_callback)
	: wxWebViewHandler(scheme)
{
	extResQryCallback = ext_res_qry_callback;
}

wxFSFile* WebViewHandler_Inet::GetFile(const wxString& uri)
{
	const auto uri_view = (char*)uri.char_str();
	logger->LogFmt(LisLog::llTrace, LogScope " GetFile %s", uri_view);

	auto norm_url = ExtResHelper::SanitizeUrl(uri_view);
	if (!UrlSchemeHandler_Inet::CanOpenUrl(norm_url)) return nullptr;

	auto result = UrlSchemeHandler_Inet::OpenFile(norm_url.c_str(), false);
	if (result) return result;

	if (extResQryCallback) {
		extResQryCallback(norm_url.c_str());
	}
	return nullptr;
}

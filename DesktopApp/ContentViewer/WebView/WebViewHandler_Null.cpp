#include "WebViewHandler_Null.h"

namespace WebViewHandler_Null_Imp
{
#define LogScope "WebView_Null"
}
using namespace WebViewHandler_Null_Imp;

WebViewHandler_Null::WebViewHandler_Null(const wxString& scheme)
	: wxWebViewHandler(scheme)
{ }

wxFSFile* WebViewHandler_Null::GetFile(const wxString& uri)
{
	logger->LogFmt(LisLog::llTrace, LogScope " GetFile %s", (char*)uri.char_str());
	return NULL;
}

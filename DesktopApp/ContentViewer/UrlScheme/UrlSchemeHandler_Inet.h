#pragma once
#include <wx/filesys.h>

class UrlSchemeHandler_Inet : public wxFileSystemHandler
{
public:
	static bool CanOpenUrl(const wxString& location);

	virtual bool CanOpen(const wxString& location) override;
	virtual wxFSFile* OpenFile(wxFileSystem& fs, const wxString& location) override;

	static wxFSFile* OpenFile(const wxString& location, bool need_download);
};

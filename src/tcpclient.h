#pragma once

#include "wx/sckaddr.h"
#include "wx/sckipc.h"
#include <wx/ipc.h>

class TcpClient : public wxTCPClient{
private:
	wxSocketClient* m_socketClient;
	wxIPV4address* m_ipv4address;
	char buffer[1024] ;
public:
	TcpClient(const wxString&, const wxString&);
	void connect();
	char* read();
	void execute(const wxString);
	bool isConnected();
	wxString hostname();
	unsigned short service();
};

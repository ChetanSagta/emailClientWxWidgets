#pragma once

#include <map>
#include "command.h"
#include "tcpclient.h"
#include "wx/string.h"

enum IMAP_STATE{
  NOT_AUTHENTICATED,
  AUTHENTICATED,
  SELECTED,
  LOGOUT
};

class IMAP {
public:
  IMAP(wxString hostname, wxString port);
  ~IMAP();

  bool send_command(Command command);
  void fetch();
  void starttls();
  void login(wxString, wxString);
  void noop();
  void capability();
  void listen_incoming();

private:
  TcpClient *m_client;
  wxString m_response;			
  IMAP_STATE m_imapState;
  wxString m_username, m_password;
  std::map<wxString, CommandType> m_commands_written;
	bool m_listening;
};

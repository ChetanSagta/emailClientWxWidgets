#include "formatter.h"
#include "imap.h"
#include <wx/wx.h>
#include <thread>

int main() {

  wxInitialize();
  wxString hostname = "localhost";
  wxString port = "143";
	IMAP imap {hostname, port};
	std::thread read_imap_response(&IMAP::listen_incoming,imap);
	imap.capability();
	imap.starttls();

	read_imap_response.join();

}

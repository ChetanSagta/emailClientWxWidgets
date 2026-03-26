#include "tcpclient.h"
#include "formatter.h"
#include "wx/socket.h"

TcpClient::TcpClient(const wxString &hostname, const wxString &port) {
  m_ipv4address = new wxIPV4address();
  m_ipv4address->Hostname(hostname);
  m_ipv4address->Service(port);
}

void TcpClient::connect() {
  m_socketClient = new wxSocketClient();
  m_socketClient->Connect(*m_ipv4address);
}

bool TcpClient::isConnected() {
  return m_socketClient->IsConnected();
}

wxString TcpClient::hostname(){
	return m_ipv4address->Hostname();
  }

unsigned short TcpClient::service(){
	return m_ipv4address->Service();
}


void TcpClient::execute(const wxString output){
	m_socketClient->Write(output, output.size());
}

char* TcpClient::read(){
	m_socketClient->Read(&buffer,1024);
	return buffer;
}   

#include "imap.h"
#include "command.h"
#include "formatter.h"
#include "tcpclient.h"
#include <unistd.h>

bool IMAP::send_command(Command command) {
  SPDLOG_INFO("Command sending to the imap server: {} ", command.get_text());
  this->m_commands_written[command.get_text()] = command.get_command_type();
  this->m_client->execute(command.get_text());
  return false;
}

IMAP::~IMAP() {}

IMAP::IMAP(wxString hostname, wxString port) {
  this->m_client = new TcpClient(hostname, port);
  this->m_client->connect();
  if (this->m_client->isConnected()) {
  this->m_imapState = IMAP_STATE::NOT_AUTHENTICATED;
  this->m_listening = true;
  }
	else{
    SPDLOG_INFO("IMAP Not Connected");
    return;
 }
}

void IMAP::noop() {
  Command *command = new Command();
  command->generate_uid();
  command->set_command_type(CommandType::NOOP);
  command->set_text(wxString("NOOP\r\n"));
  send_command(*command);
}

void IMAP::capability() {
  Command *command = new Command();
  command->generate_uid();
  command->set_command_type(CommandType::CAPABILITY);
  command->set_text(wxString("CAPABILITY\r\n"));
  this->send_command(*command);
}

void IMAP::fetch() {
  if (m_imapState != IMAP_STATE::SELECTED) {
    SPDLOG_INFO("IMAP State Should be selected: ");
    return;
  }
}

void IMAP::starttls() {
  if (m_imapState == IMAP_STATE::NOT_AUTHENTICATED) {
    // a002 STARTTLS
    SPDLOG_INFO("Creating StartTtls Command");
    Command *command = new Command();
    command->generate_uid();
    command->set_text("STARTTLS\r\n");
    command->set_command_type(CommandType::STARTTLS);
    this->send_command(*command);
  } else {
    SPDLOG_INFO("The Client should be authenticated");
    return;
  }
}

void IMAP::login(wxString username, wxString password) {
  Command *command = new Command();
  command->generate_uid();
  command->set_text(wxString("Login " + username + " " + password + "\r\n"));
  command->set_command_type(CommandType::LOGIN);
  this->send_command(*command);
}

void IMAP::listen_incoming() {

  while (m_listening) {
    char* buffer = this->m_client->read();
    if (buffer == nullptr) {
			m_listening = false;
		}
		SPDLOG_INFO("Buffer: {}", buffer);
  }
}

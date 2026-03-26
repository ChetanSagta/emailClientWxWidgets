#pragma once
#include "wx/string.h"
 
enum CommandType {
  CAPABILITY,
  LOGIN,
  FETCH,
  STARTTLS,
  NOOP
};

class Command {

public:
  wxString toString();
  void generate_uid();
  void set_text(wxString);
  void set_command_type(CommandType);
  CommandType get_command_type();
  wxString get_text();
  Command();
  ~Command();
  
private:
  static Command *p_command;
  static int m_uid;
  wxString m_text;
  CommandType m_command_type;
};

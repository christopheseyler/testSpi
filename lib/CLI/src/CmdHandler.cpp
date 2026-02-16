#include "CmdHandler.h"

namespace cmd_handler
{
    void CmdHandler::process_command(CmdContext &cmd_context)
    {
        auto it = _handlers.find(std::string(cmd_context.command));
        if (it == _handlers.end())
        {
            cmd_context.status = CmdStatus::UnknownCommand;
            cmd_context.answer = "Command not found";
            return;
        }

        auto handler = it->second;
        handler(cmd_context);
    }
}
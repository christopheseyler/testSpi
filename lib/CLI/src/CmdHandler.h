#pragma once

#include <string>
#include <vector>
#include <map>
#include <stdexcept>
#include <functional>

namespace cmd_handler
{

    class CmdHandler
    {
    public:

        enum class CmdStatus
        {
            Ok,
            UnknownError,
            UnknownCommand,
            InvalidArgument,
            TooManyArguments,
            TooFewArguments
        };  

        static constexpr std::string_view cmdStatusToString(CmdStatus status)
        {
            switch (status)
            {
                case CmdStatus::Ok:
                    return "Ok";
                case CmdStatus::UnknownError:
                    return "UnknownError";
                case CmdStatus::UnknownCommand:
                    return "UnknownCommand";
                case CmdStatus::InvalidArgument:
                    return "InvalidArgument";
                case CmdStatus::TooManyArguments:
                    return "TooManyArguments";
                case CmdStatus::TooFewArguments:
                    return "TooFewArguments";
                default:
                    return "InvalidStatus";
            }
        }

        class CmdContext
        {
        public:

            CmdContext(const char *command) : command(command) {};

            const std::string_view command;
            std::vector<std::string_view> args;

            std::string answer{"Unknown error"};

            CmdStatus status{CmdStatus::UnknownError};
            
            
            
        };

        using cmdHandler = std::function<void(CmdHandler::CmdContext &)>;
       
        
        CmdHandler() = default;
        ~CmdHandler() = default;

        void process_command(CmdContext &cmd_context);

        void register_command(const char *cmd, cmdHandler handler)
        {
            if (_handlers.find(cmd) != _handlers.end()) {
                throw std::runtime_error("Command already registered");
            }

            _handlers[cmd] = handler;
        }

        auto get_registered_commands() const
        {
            std::vector<std::string> cmds;
            for (const auto &pair : _handlers)
            {
                cmds.push_back(pair.first);
            }
            return cmds;
        }

    private:
        std::map<std::string, cmdHandler> _handlers;
       
    };
}
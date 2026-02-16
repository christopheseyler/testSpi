#include <vector>
#include <memory>
#include <string>
#include "ConsoleStream.h"
#include "CmdHandler.h"

namespace libcli 
{
    class CLI {
        public:
        
            CLI(ConsoleStream &console ) : _prompt(nullptr), _answer_format("\r\n%S (%s) : %a"), _echo(false), _input_buffer(), _console(console) 
            {
                register_builtin_commands();
            };
            ~CLI() = default;


            void set_prompt(const char *prompt);
            /* set answser format where %s is the command status value in hex, %S is the status string, %e the error message and %a the anwser*/
            void set_answer_format(const char *prompt);

            void echo(bool enable);

            void start();
            void update();

            void register_command(const char *cmd, cmd_handler::CmdHandler::cmdHandler handler)
            {
                _cmd_handler.register_command(cmd, handler);
            }

        private:

            void print_prompt();
            void print_answer(cmd_handler::CmdHandler::CmdContext &cmd_context);

            const char *_prompt;
            const char *_answer_format;
            bool _echo;

            std::unique_ptr<cmd_handler::CmdHandler::CmdContext> parse_command();
            void process_command(cmd_handler::CmdHandler::CmdContext &cmd_context);
            
            std::vector<char> _input_buffer;

            ConsoleStream &_console;
            cmd_handler::CmdHandler _cmd_handler;

            
            void cmd_handler_echo(cmd_handler::CmdHandler::CmdContext &cmd_context)
            {
                if (cmd_context.args.size() != 1)
                {
                    cmd_context.status = cmd_handler::CmdHandler::CmdStatus::InvalidArgument;
                    cmd_context.answer = "Usage: echo <on|off>";
                    return;
                }

                std::string_view arg = cmd_context.args[0];
                if (arg == "on")
                {
                    echo(true);
                    cmd_context.status = cmd_handler::CmdHandler::CmdStatus::Ok;
                    cmd_context.answer = "Echo enabled";
                }
                else if (arg == "off")
                {
                    echo(false);
                    cmd_context.status = cmd_handler::CmdHandler::CmdStatus::Ok;
                    cmd_context.answer = "Echo disabled";
                }
                else
                {
                    cmd_context.status = cmd_handler::CmdHandler::CmdStatus::InvalidArgument;
                    cmd_context.answer = "Usage: echo <on|off>";
                }
            }

            void cmd_handler_help(cmd_handler::CmdHandler::CmdContext &cmd_context)
            {
                std::string answer = "Available commands:\r\n";
                for (const auto &cmd : _cmd_handler.get_registered_commands())
                {
                    answer += " - ";
                    answer += cmd;
                    answer += "\r\n";
                }
                cmd_context.status = cmd_handler::CmdHandler::CmdStatus::Ok;
                cmd_context.answer = answer.c_str();
            }

            void cmd_handler_mode(cmd_handler::CmdHandler::CmdContext &cmd_context)
            {
                if (cmd_context.args.size() != 1)
                {
                    cmd_context.status = cmd_handler::CmdHandler::CmdStatus::InvalidArgument;
                    cmd_context.answer = "Usage: mode <cli|cmd>";
                    return;
                }

                std::string_view arg = cmd_context.args[0];
                if (arg == "cmd")
                {
                    set_answer_format("#%s(%S)*%a*");
                    echo(false);
                    cmd_context.status = cmd_handler::CmdHandler::CmdStatus::Ok;
                    cmd_context.answer = "Mode set to CMD";
                }
                else if (arg == "cli")
                {
                    set_answer_format("\r\n%S (%s) : %e : %a");
                    echo(true);
                    cmd_context.status = cmd_handler::CmdHandler::CmdStatus::Ok;
                    cmd_context.answer = "Mode set to CLI";
                }
                else
                {
                    cmd_context.status = cmd_handler::CmdHandler::CmdStatus::InvalidArgument;
                    cmd_context.answer = "Usage: mode <cli|cmd>";
                }
            }

            void register_builtin_commands()
            {
                _cmd_handler.register_command("echo", [this](cmd_handler::CmdHandler::CmdContext &ctx){ cmd_handler_echo(ctx); });
                _cmd_handler.register_command("help", [this](cmd_handler::CmdHandler::CmdContext &ctx){ cmd_handler_help(ctx); });  
                _cmd_handler.register_command("mode", [this](cmd_handler::CmdHandler::CmdContext &ctx){ cmd_handler_mode(ctx); });
            }
    };
}
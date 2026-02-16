#include "CLI.h"

namespace libcli
{
    void CLI::start()
    {
        print_prompt();
    }

    void CLI::set_prompt(const char *prompt)
    {
        _prompt = prompt;
    }

    void CLI::set_answer_format(const char *prompt)
    {
        _answer_format = prompt;
    }

    
    void CLI::echo(bool enable)
    {
        _echo = enable;
    }

    void CLI::update()
    {
        if (_console.available())
        {
            char c = _console.read();
            
            switch (c)
            {
            case '\r':
            case '\n':
                {
                    _input_buffer.push_back('\0');
                    auto cmd_context = parse_command();

                    if (cmd_context)
                        process_command(*cmd_context.get());
                    
                    _input_buffer.clear();
                    print_prompt();
                }
                break;
            
            case '\t':
                break;

            case '\b':
                if (!_input_buffer.empty())
                {
                    _input_buffer.pop_back();
                    if (_echo)
                    {
                        _console.write("\b \b");
                        
                    }
                }
                break;
            
            default:
                if (_echo)
                {
                    _console.write(c);
                }

                _input_buffer.push_back(c);
            }
        }
    }

    void CLI::print_prompt()
    {
        if (_prompt)
        {
            _console.write(_prompt);
        }
    }

    void CLI::print_answer(cmd_handler::CmdHandler::CmdContext &cmd_context)
    {
        if (_answer_format)
        {
            std::string answer;
            const char *ptr = _answer_format;
            while (*ptr)
            {
                if (*ptr == '%')
                {
                    ptr++;
                    switch (*ptr)
                    {
                    case 'S':
                        answer += cmd_handler::CmdHandler::cmdStatusToString(cmd_context.status);
                        break;

                    case 's':
                    {
                        char buf[11];
                        std::snprintf(buf, sizeof(buf), "0x%X", static_cast<unsigned>(cmd_context.status));
                        answer += buf;
                        break;
                    }
                       

                    case 'a':
                        answer += cmd_context.answer;
                        break;

                    default:
                        // Invalid format specifier, ignore
                        break;
                    }
                }
                else
                {
                    answer += *ptr;
                }
                ptr++;
            }

            _console.write(answer.c_str());
        }
       
       


    }

   

   
    /* This method parse the input_buffer to extract the command and all the arguments in a zero copy way
    by replacing the space characters after command and arguments by \0 */
    std::unique_ptr<cmd_handler::CmdHandler::CmdContext> CLI::parse_command()
    {

                std::unique_ptr<cmd_handler::CmdHandler::CmdContext> context;
                
                if (_input_buffer.empty())
                {
                    return nullptr;
                }

                char *buffer = _input_buffer.data();
                char *ptr = buffer;
                
                // Skip leading spaces
                while (*ptr == ' ')
                {
                    ptr++;
                }
                
                // Extract command
                if (*ptr != '\0')
                {

                    const auto cmd_start = ptr;
                    
                    while (*ptr != ' ' && *ptr != '\0')
                    {
                        ptr++;
                    }
                    if (*ptr == ' ')
                    {
                        *ptr = '\0';
                        ptr++;
                    }

                    context = std::make_unique<cmd_handler::CmdHandler::CmdContext>(cmd_start);

                    // Extract arguments
                    while (*ptr != '\0')
                    {
                        // Skip spaces
                        while (*ptr == ' ')
                        {
                            ptr++;
                        }
                        
                        if (*ptr != '\0')
                        {
                            const auto arg_start = ptr;
                            
                            while (*ptr != ' ' && *ptr != '\0')
                            {
                                ptr++;
                            }
                            if (*ptr == ' ')
                            {
                                *ptr = '\0';
                                ptr++;
                            }

                            context->args.push_back(arg_start);
                        }
                    }
                }
                
                



        return context;
    }

    void CLI::process_command(cmd_handler::CmdHandler::CmdContext &cmd_context)
    {
        

        _cmd_handler.process_command(cmd_context);
        print_answer(cmd_context);
    }



} // namespace libcli


#if 0
void dump()
            {
                Serial.print("Command: ");
                Serial.println(command.data());

                Serial.print("Arguments: ");
                for (const auto &arg : args)
                {
                    Serial.print(arg.data());
                    Serial.print(" ");
                }
                Serial.println();

                Serial.print("Status: ");
                switch (status)
                {
                    case CmdStatus::Ok:
                        Serial.println("Ok");
                        break;
                    case CmdStatus::UnknownError:
                        Serial.println("UnknownError");
                        break;
                    case CmdStatus::UnknownCommand:
                        Serial.println("UnknownCommand");
                        break;
                    case CmdStatus::InvalidArgument:
                        Serial.println("InvalidArgument");
                        break;
                    case CmdStatus::TooManyArguments:
                        Serial.println("TooManyArguments");
                        break;
                    case CmdStatus::TooFewArguments:
                        Serial.println("TooFewArguments");
                        break;
                }

                Serial.print("Answer: ");
                Serial.println(answer.c_str());
            }

#endif
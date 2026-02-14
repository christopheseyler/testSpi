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

    void CLI::set_answer_prefix(const char *prompt)
    {
        _answer_prefix = prompt;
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

        void CLI::print_answer_prefix()
        {
           if (_answer_prefix)
           {
                _console.write(_answer_prefix);
           }
    }

    /* This method parse the input_buffer to extract the command and all the arguments in a zero copy way
    by replacing the space characters after command and arguments by \0 */
    std::unique_ptr<CLI::CmdContext> CLI::parse_command()
    {

                std::unique_ptr<CLI::CmdContext> context;
                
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

                    context = std::make_unique<CLI::CmdContext>(cmd_start);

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

    void CLI::process_command(CLI::CmdContext &cmd_context)
    {

        print_answer_prefix();

        cmd_context.dump();

        

    }

} // namespace libcli

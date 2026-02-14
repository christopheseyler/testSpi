#include <Arduino.h>
#include <vector>
#include <memory>
#include <string>
#include "Console.h"

namespace libcli 
{

    

    class CLI {
       
        public:


            class CmdContext
            {
            public:

                CmdContext(const char *command) : command(command) {};


                std::string_view command;
                std::vector<std::string_view> args;


                void dump()
                {
                    Serial.print("\r\nCommand: ");
                    Serial.println(command.data());

                    for (size_t i = 0; i < args.size(); i++)
                    {
                        Serial.print("Arg ");
                        Serial.print(i);
                        Serial.print(": ");
                        Serial.println(args[i].data());
                    }
                }
            };

            using cmdHandler=void(*)(CLI::CmdContext &);
        
            CLI(Console &console ) : _prompt(nullptr), _answer_prefix(nullptr), _echo(false), _input_buffer(), _console(console) {};
            ~CLI() = default;


            void set_prompt(const char *prompt);
            void set_answer_prefix(const char *prompt);

            void echo(bool enable);

            void start();
            void update();



        private:

            void print_prompt();
            void print_answer_prefix();

            const char *_prompt;
            const char *_answer_prefix;
            bool _echo;

            std::unique_ptr<CmdContext> parse_command();
            void process_command(CLI::CmdContext &cmd_context);

            std::vector<char> _input_buffer;

             Console &_console;
            




    };
}
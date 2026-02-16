#ifdef ARDUINO

#include <Arduino.h>
#include <CLI.h>
#include <ConsoleArduino.h>
#include "CmdHandlers_TestsRunner.h"
#include <memory>


using libcli::CLI;


ConsoleArduino console;
CLI cli(console);
tests_runner::TestsRunner tests_runner;
tests_runner::CmdHandlers_TestsRunner cmd_handlers_tests_runner(tests_runner);




void cmd_handler_test(cmd_handler::CmdHandler::CmdContext &cmd_context)
{
    cmd_context.status = cmd_handler::CmdHandler::CmdStatus::Ok;
    cmd_context.answer = "Test command executed successfully";
}

void register_application_commands()
{
    cli.register_command("test", cmd_handler_test);
    cli.register_command("testcase_list", [](cmd_handler::CmdHandler::CmdContext &ctx){ cmd_handlers_tests_runner.cmd_handler_list(ctx); });
    cli.register_command("testcase_select", [](cmd_handler::CmdHandler::CmdContext &ctx){ cmd_handlers_tests_runner.cmd_handler_select(ctx); });
    cli.register_command("testcase_run", [](cmd_handler::CmdHandler::CmdContext &ctx){ cmd_handlers_tests_runner.cmd_handler_run(ctx); });
    cli.register_command("testcase_result", [](cmd_handler::CmdHandler::CmdContext &ctx){ cmd_handlers_tests_runner.cmd_handler_result(ctx); });
    

}   

void setup() {
    // Enable Serial connection at given baud rate

    register_application_commands();

    console.begin(115200);

    Serial.println();
    Serial.println("Hello World!");

    cli.set_prompt("\r\ncli> ");
    cli.echo(true);
    cli.start();
    



}

void loop() 
{
  cli.update();

}


#if 0

#include <SimpleCLI.h>

// Create CLI Object
SimpleCLI cli;

// Commands
Command ping;

// Callback function for ping command
void pingCallback(cmd* c) {
    Command cmd(c); // Create wrapper object

    Serial.println("Pong!");
}

// Callback in case of an error
void errorCallback(cmd_error* e) {
    CommandError cmdError(e); // Create wrapper object

    Serial.print("ERROR: ");
    Serial.println(cmdError.toString());

    if (cmdError.hasCommand()) {
        Serial.print("Did you mean \"");
        Serial.print(cmdError.getCommand().toString());
        Serial.println("\"?");
    }
}

void setup() {
    // Enable Serial connection at given baud rate
    Serial.begin(115200);

    // Wait a bit until device is started
    delay(2000);

    // Print something to let us know that everything is working so far
    Serial.println("Hello World!");

    // Create the ping command with callback function
    ping = cli.addCmd("ping", pingCallback);

    // [Optional] Check if our command was successfully added
    if (!ping) {
        Serial.println("Something went wrong :(");
    } else {
        Serial.println("Ping was added to the CLI!");
    }

    // Set error Callback
    cli.setOnError(errorCallback);

    // Start the loop
    Serial.println("Type ping to see what happens!");
}

void loop() {
    // Check if user typed something into the serial monitor
    if (Serial.available()) {
        // Read out string from the serial monitor
        String input = Serial.readStringUntil('\n');

        // Echo the user input
        Serial.print("# ");
        Serial.println(input);

        // Parse the user input into the CLI
        cli.parse(input);
    }
}

#endif
#else

#include <gtest/gtest.h>
int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    // if you plan to use GMock, replace the line above with
    // ::testing::InitGoogleMock(&argc, argv);

    if (RUN_ALL_TESTS())
    ;

    // Always return zero-code and allow PlatformIO to parse results
    return 0;
}
#endif
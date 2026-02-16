#pragma once
#include "TestsRunner.h"
#include "CmdHandler.h"

namespace tests_runner
{
    class CmdHandlers_TestsRunner
    {
    public:
        CmdHandlers_TestsRunner(TestsRunner &tests_runner) : _tests_runner(tests_runner) {}

        void cmd_handler_list(cmd_handler::CmdHandler::CmdContext &cmd_context)
        {
            cmd_context.status = cmd_handler::CmdHandler::CmdStatus::Ok;
            cmd_context.answer = _tests_runner.get_test_list().c_str();
        }

        void cmd_handler_select(cmd_handler::CmdHandler::CmdContext &cmd_context)
        {
            if (cmd_context.args.size() != 1)
            {
                cmd_context.status = cmd_handler::CmdHandler::CmdStatus::InvalidArgument;
                cmd_context.answer = "Usage: select <test_index>";
                return;
            }

            try
            {
                uint32_t index = std::stoul(std::string(cmd_context.args[0]));
                if (_tests_runner.select_test(index))
                {
                    cmd_context.status = cmd_handler::CmdHandler::CmdStatus::Ok;
                    cmd_context.answer = "Test selected successfully";
                }
                else
                {
                    cmd_context.status = cmd_handler::CmdHandler::CmdStatus::InvalidArgument;
                    cmd_context.answer = "Invalid test index";
                }
            }
            catch (const std::exception &e)
            {
                cmd_context.status = cmd_handler::CmdHandler::CmdStatus::InvalidArgument;
                cmd_context.answer = "Usage: select <test_index>";
            }
        }

        void cmd_handler_run(cmd_handler::CmdHandler::CmdContext &cmd_context)
        {
            _tests_runner.run_current_test();
            cmd_context.status = cmd_handler::CmdHandler::CmdStatus::Ok;
            cmd_context.answer = "Test started";
        }

        void cmd_handler_result(cmd_handler::CmdHandler::CmdContext &cmd_context)
        {
            if (_tests_runner.is_current_test_complete())
            {
                cmd_context.status = cmd_handler::CmdHandler::CmdStatus::Ok;
                cmd_context.answer = _tests_runner.get_current_test_result().c_str();
            }
            else
            {
                cmd_context.status = cmd_handler::CmdHandler::CmdStatus::Ok;
                cmd_context.answer = "Test is still running";
            }
        }

        void cmd_handler_current(cmd_handler::CmdHandler::CmdContext &cmd_context)
        {
            cmd_context.status = cmd_handler::CmdHandler::CmdStatus::Ok;
            cmd_context.answer = _tests_runner.get_current_test_name().c_str();
        }

        void cmd_handler_is_completed(cmd_handler::CmdHandler::CmdContext &cmd_context)
        {
            if (_tests_runner.is_current_test_completed())
            {
                cmd_context.status = cmd_handler::CmdHandler::CmdStatus::Ok;
                cmd_context.answer = "YES";
            }
            else
            {
                cmd_context.status = cmd_handler::CmdHandler::CmdStatus::Ok;
                cmd_context.answer = "NO";
            }
        }

    private:
        TestsRunner &_tests_runner;
    };
}
#pragma once
#include <vector>
#include "TestCase.h"
#include <memory>

namespace tests_runner
{
 
    class TestsRunner
    {
    public:
        TestsRunner() = default;
        ~TestsRunner() = default;

        void add_test(std::unique_ptr<TestCase> test_case)
        {
            _test_cases.push_back(std::move(test_case));
        }

        bool select_test(uint32_t index)
        {
            if (index < _test_cases.size())
            {
                _current_test_case = _test_cases[index].get();
                return true;
            }
            return false;
        }

        void run_current_test()
        {
            if (_current_test_case)
            {
                _current_test_case->run();
            }
        }
    
        bool is_current_test_completed() const
        {
            return _current_test_case ? _current_test_case->is_completed() : false;
        }
    
        std::string get_current_test_result() const
        {
            return _current_test_case ? _current_test_case->get_result() : "No test selected";
        }

        const std::string& get_current_test_name() const
        {
            static const std::string no_test = "No test selected";
            return _current_test_case ? _current_test_case->get_name() : no_test;
        }

        const std::string get_test_list() const
        {
            std::string list;
            for (size_t i = 0; i < _test_cases.size(); ++i)
            {
                list += std::to_string(i) + ": " + _test_cases[i]->get_name() + "\n";
            }
            return list;
        }

    private:
        std::vector<std::unique_ptr<TestCase>> _test_cases;

        TestCase * _current_test_case{nullptr};

    };
}
#pragma once
#include <string>

namespace tests_runner
{
   class TestCase
    {
    public:
        virtual ~TestCase() = default;
        virtual void run() = 0;
        virtual bool is_completed() const = 0;
        virtual std::string get_result() const = 0;
        virtual const std::string& get_name() const = 0;
    };
}
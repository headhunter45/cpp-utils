/**********************************************************************************************************************
 *                                                                                                                    *
 * @file console_logger_test.cpp                                                                                      *
 *                                                                                                                    *
 * @brief Defines tests for the ConsoleLogger class that is a logging destination for the Logger class declared in    *
 * logger.h.                                                                                                          *
 * @copyright Copyright (C) 2023 by Tom Hicks <headhunter3@gmail.com>                                                 *
 *                                                                                                                    *
 * Licensed under the MIT license see below for details.                                                              *
 *                                                                                                                    *
 *  MIT License                                                                                                       *
 *                                                                                                                    *
 * Copyright (c) 2023 Tom Hicks <headhunter3@gmail.com>                                                               *
 *                                                                                                                    *
 * Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated       *
 * documentation files (the "Software"), to deal in the Software without restriction, including without limitation    *
 * the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and   *
 * to permit persons to whom the Software is furnished to do so, subject to the following conditions:                 *
 *                                                                                                                    *
 * The above copyright notice and this permission notice shall be included in all copies or substantial portions of   *
 * the Software.                                                                                                      *
 *                                                                                                                    *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO   *
 * THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE     *
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF          *
 * CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS  *
 * IN THE SOFTWARE.                                                                                                   *
 *                                                                                                                    *
 **********************************************************************************************************************/
#include <cpputils/console_logger.h>

#include <iostream>
#include <regex>
#include <sstream>
#include <stdexcept>
#include <tuple>

#include <cpputils/logger.h>
#include "tinytest.h"

namespace {
using CPPUtils::ConsoleLogger;
using CPPUtils::Logger;
using std::cout;
using std::make_shared;
using std::make_tuple;
using std::ostream;
using std::ostringstream;
using std::string;
using TinyTest::ExecuteSuite;
using TinyTest::MakeTest;
using TinyTest::MakeTestSuite;
using TinyTest::TestResults;
string no_errors = "no errors";

// Check each timestamp independently so entries can span a second or date boundary.
string NormalizeTimestamps(const string &output) {
  static const std::regex timestamp(
      R"(\[([0-9]{4})-(0[1-9]|1[0-2])-([0-9]{2})T([01][0-9]|2[0-3]):[0-5][0-9]:[0-5][0-9]Z\])");
  static const int days_in_month[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  for (std::sregex_iterator it(output.begin(), output.end(), timestamp); it != std::sregex_iterator(); ++it) {
    const int year = std::stoi((*it)[1]);
    const int month = std::stoi((*it)[2]);
    const int day = std::stoi((*it)[3]);
    const bool leap = year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
    if (year == 0 || day < 1 || day > days_in_month[month - 1] + (month == 2 && leap)) {
      return "Invalid date in " + output;
    }
  }
  return std::regex_replace(output, timestamp, "<UTC>");
}

} // namespace

TestResults test_ConsoleLogger_LogMessage() {
  auto log_message = [](const Logger::MessageType &type, const string &message) -> string {
    ostringstream errors;
    ostringstream output;
    auto destination = make_shared<ConsoleLogger>();
    destination->SetOutputStream(output);
    destination->LogMessage(type, message);
    return output.str();
  };
  return ExecuteSuite(MakeTestSuite("CPPUtils::ConsoleLogger::LogMessage(cosnt std::string&)",
                                    log_message,
                                    {MakeTest("should print \"[Debug] this is a message\"",
                                              (string) "[Debug] this is a message\n",
                                              make_tuple(Logger::MessageType::Debug, "this is a message")),
                                     MakeTest("should print \"[Error] this is an error\"",
                                              (string) "[Error] this is an error\n",
                                              make_tuple(Logger::MessageType::Error, "this is an error")),
                                     MakeTest("should print \"[Wtf] what a terrible failure\"",
                                              (string) "[Wtf] what a terrible failure\n",
                                              make_tuple(Logger::MessageType::Wtf, "what a terrible failure")),
                                     MakeTest("should print \"[Info] this is some information\"",
                                              (string) "[Info] this is some information\n",
                                              make_tuple(Logger::MessageType::Info, "this is some information")),
                                     MakeTest("should print \"[Warning] this is a warning\"",
                                              (string) "[Warning] this is a warning\n",
                                              make_tuple(Logger::MessageType::Warning, "this is a warning")),
                                     MakeTest("should print \"[Verbose] this is verbose\"",
                                              (string) "[Verbose] this is verbose\n",
                                              make_tuple(Logger::MessageType::Verbose, "this is verbose")),
                                     MakeTest("should print \"[Unclassified] unclassified message\"",
                                              (string) "[Unclassified] unclassified message\n",
                                              make_tuple((Logger::MessageType)1000, "unclassified message"))}));
}

TestResults test_ConsoleLogger_LogErrorWithMessage() {
  auto log_error = [](const Logger::MessageType &type, const std::exception &ex) -> string {
    ostringstream errors;
    ostringstream output;
    auto destination = make_shared<ConsoleLogger>();
    destination->SetOutputStream(output);
    destination->LogError(type, ex);
    return output.str();
  };
  return ExecuteSuite(
      MakeTestSuite("CPPUtils::ConsoleLogger::LogError(const std::exception&)",
                    log_error,
                    {MakeTest("should print \"[Debug] caught exception: this is an exception\"",
                              (string) "[Debug] caught exception: this is an exception\n",
                              make_tuple(Logger::MessageType::Debug, std::runtime_error("this is an exception"))),
                     MakeTest("should print \"[Error] caught exception: this is an error\"",
                              (string) "[Error] caught exception: this is an error\n",
                              make_tuple(Logger::MessageType::Error, std::runtime_error("this is an error"))),
                     MakeTest("should print \"[Wtf] caught exception: what a terrible failure\"",
                              (string) "[Wtf] caught exception: what a terrible failure\n",
                              make_tuple(Logger::MessageType::Wtf, std::runtime_error("what a terrible failure"))),
                     MakeTest("should print \"[Info] caught exception: this is some information\"",
                              (string) "[Info] caught exception: this is some information\n",
                              make_tuple(Logger::MessageType::Info, std::runtime_error("this is some information"))),
                     MakeTest("should print \"[Warning] caught exception: this is a warning\"",
                              (string) "[Warning] caught exception: this is a warning\n",
                              make_tuple(Logger::MessageType::Warning, std::runtime_error("this is a warning"))),
                     MakeTest("should print \"[Verbose] caught exception: this is verbose\"",
                              (string) "[Verbose] caught exception: this is verbose\n",
                              make_tuple(Logger::MessageType::Verbose, std::runtime_error("this is verbose"))),
                     MakeTest("should print \"[Unclassified] caught exception: unclassified message\"",
                              (string) "[Unclassified] caught exception: unclassified message\n",
                              make_tuple((Logger::MessageType)1000, std::runtime_error("unclassified message")))}));
}

TestResults test_ConsoleLogger_LogErrorWithoutMessage() {
  auto log_error = [](const Logger::MessageType &type, const std::string &message, const std::exception &ex) -> string {
    ostringstream errors;
    ostringstream output;
    auto destination = make_shared<ConsoleLogger>();
    destination->SetOutputStream(output);
    destination->LogError(type, message, ex);
    return output.str();
  };
  return ExecuteSuite(MakeTestSuite(
      "CPPUtils::ConsoleLogger::LogError(const std::string&, const std::exception&)",
      log_error,
      {
          MakeTest(
              "should print \"[Debug] this is a message with caught exception this is an exception\"",
              (string) "[Debug] this is a message with caught exception this is an exception\n",
              make_tuple(Logger::MessageType::Debug, "this is a message", std::runtime_error("this is an exception"))),
          MakeTest(
              "should print \"[Error] this is an error with caught exception this is an exception\"",
              (string) "[Error] this is an error with caught exception this is an exception\n",
              make_tuple(Logger::MessageType::Error, "this is an error", std::runtime_error("this is an exception"))),
          MakeTest("should print \"[Wtf] what a terrible failure with caught exception this is an exception\"",
                   (string) "[Wtf] what a terrible failure with caught exception this is an exception\n",
                   make_tuple(Logger::MessageType::Wtf,
                              "what a terrible failure",
                              std::runtime_error("this is an exception"))),
          MakeTest("should print \"[Info] this is some information with caught exception this is an exception\"",
                   (string) "[Info] this is some information with caught exception this is an exception\n",
                   make_tuple(Logger::MessageType::Info,
                              "this is some information",
                              std::runtime_error("this is an exception"))),
          MakeTest("should print \"[Warning] this is a warning with caught exception this is an exception\"",
                   (string) "[Warning] this is a warning with caught exception this is an exception\n",
                   make_tuple(
                       Logger::MessageType::Warning, "this is a warning", std::runtime_error("this is an exception"))),
          MakeTest(
              "should print \"[Verbose] this is verbose with caught exception this is an exception\"",
              (string) "[Verbose] this is verbose with caught exception this is an exception\n",
              make_tuple(Logger::MessageType::Verbose, "this is verbose", std::runtime_error("this is an exception"))),
          MakeTest("should print \"[Unclassified] unclassified message with caught exception this is an exception\"",
                   (string) "[Unclassified] unclassified message with caught exception this is an exception\n",
                   make_tuple(
                       (Logger::MessageType)1000, "unclassified message", std::runtime_error("this is an exception"))),
      }));
}

TestResults test_ConsoleLogger_SetOutputStream() {
  auto set_get_output_stream = [](std::ostream &os, bool only_get) -> bool {
    auto destination = make_shared<ConsoleLogger>();
    if (!only_get) {
      destination->SetOutputStream(os);
    }
    return &destination->GetOutputStream() == &os;
  };
  std::ostringstream os1;
  return ExecuteSuite(MakeTestSuite(
      "CPPUtils::ConsoleLogger::Set/GetOutputStream(std::ostream&)",
      set_get_output_stream,
      {
          MakeTest("should get cout by default", true, make_tuple(std::ref(std::cout), true)),
          MakeTest("should set and get the same output stream", true, make_tuple(std::ref(std::cout), false)),
          MakeTest("should set and get the same output stream", true, make_tuple(std::ref((std::ostream &)os1), false)),
      }));
}

TestResults test_ConsoleLogger_Timestamps() {
  auto log_entries = []() {
    ostringstream output;
    ConsoleLogger destination;
    destination.SetOutputStream(output);
    const std::runtime_error ex("test error");
    for (bool enabled : {true, false}) {
      destination.SetTimestampsEnabled(enabled);
      destination.LogMessage(Logger::Info, "ready");
      destination.LogError(Logger::Error, ex);
      destination.LogError(Logger::Warning, "retry", ex);
    }
    return NormalizeTimestamps(output.str());
  };
  return ExecuteSuite(MakeTestSuite(
      "CPPUtils::ConsoleLogger::SetTimestampsEnabled",
      log_entries,
      {MakeTest("should toggle one prefix per message and per exception overload",
                string("<UTC> [Info] ready\n"
                       "<UTC> [Error] caught exception: test error\n"
                       "<UTC> [Warning] retry with caught exception test error\n"
                       "[Info] ready\n"
                       "[Error] caught exception: test error\n"
                       "[Warning] retry with caught exception test error\n"),
                make_tuple())}));
}

TestResults test_ConsoleLogger_LogTimestamp() {
  auto switch_stream = [](bool enabled) {
    ostringstream first, second;
    ConsoleLogger destination;
    destination.SetOutputStream(first);
    destination.SetTimestampsEnabled(enabled);
    destination.LogMessage(Logger::Info, "before");
    destination.SetOutputStream(second);
    const string on_switch = second.str();
    destination.LogTimestamp();
    const string marker = NormalizeTimestamps(second.str());
    destination.LogMessage(Logger::Info, "after");
    return make_tuple(NormalizeTimestamps(first.str()), on_switch, marker, NormalizeTimestamps(second.str()));
  };
  return ExecuteSuite(MakeTestSuite(
      "CPPUtils::ConsoleLogger::LogTimestamp",
      switch_stream,
      {MakeTest("should mark only the new stream and leave prefixes disabled",
                make_tuple(string("[Info] before\n"), string(), string("<UTC>\n"), string("<UTC>\n[Info] after\n")),
                make_tuple(false)),
       MakeTest("should mark only the new stream and keep prefixes enabled",
                make_tuple(string("<UTC> [Info] before\n"),
                           string(),
                           string("<UTC>\n"),
                           string("<UTC>\n<UTC> [Info] after\n")),
                make_tuple(true))}));
}

TestResults test_ConsoleLogger_TimestampFiltering() {
  auto log = []() {
    ostringstream timed_output, plain_output;
    auto timed = make_shared<ConsoleLogger>();
    auto plain = make_shared<ConsoleLogger>();
    timed->SetOutputStream(timed_output);
    plain->SetOutputStream(plain_output);
    timed->SetTimestampsEnabled(true);
    timed->SetMinType(Logger::Info);
    timed->SetMaxType(Logger::Warning);
    auto logger = Logger::GetUnique();
    logger->AddDestination(timed);
    logger->AddDestination(plain);
    logger->LogDebug("low");
    logger->LogInfo("accepted");
    logger->LogError(std::runtime_error("high"));
    return make_tuple(NormalizeTimestamps(timed_output.str()), plain_output.str());
  };
  return ExecuteSuite(MakeTestSuite(
      "CPPUtils::ConsoleLogger with CPPUtils::Logger",
      log,
      {MakeTest("should prefix only accepted entries on the enabled destination",
                make_tuple(string("<UTC> [Info] accepted\n"),
                           string("[Debug] low\n[Info] accepted\n[Error] caught exception: high\n")),
                make_tuple())}));
}

int main(int argc, char *argv[]) {
  TestResults results;

  results += test_ConsoleLogger_LogMessage();
  results += test_ConsoleLogger_LogErrorWithMessage();
  results += test_ConsoleLogger_LogErrorWithoutMessage();
  results += test_ConsoleLogger_SetOutputStream();
  results += test_ConsoleLogger_Timestamps();
  results += test_ConsoleLogger_LogTimestamp();
  results += test_ConsoleLogger_TimestampFiltering();

  PrintResults(cout, results);

  return results.Failed() + results.Errors();
}

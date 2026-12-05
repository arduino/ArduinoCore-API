/*
 * Copyright (c) 2020 Arduino.  All rights reserved.
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 */
/**************************************************************************************
 * INCLUDE
 **************************************************************************************/
#include <catch2/catch_test_macros.hpp>
#include <StreamMock.h>
/**************************************************************************************
 * TEST CODE
 **************************************************************************************/
TEST_CASE ("Testing readln(char *buffer, int length)", "[Stream-readln-01]")
{
  StreamMock mock;
  WHEN ("the stream is empty")
  {
    char buf[32] = {0};
    REQUIRE(mock.readln(buf, sizeof(buf)) == -1);
    REQUIRE(strncmp(buf, "", sizeof(buf)) == 0);
  }
  WHEN ("the stream contains a Unix (LF) terminated line")
  {
    char buf[32] = {0};
    mock << "Hello\nWorld\n";
    REQUIRE(mock.readln(buf, sizeof(buf)) == strlen("Hello"));
    REQUIRE(strncmp(buf, "Hello", sizeof(buf)) == 0);
    REQUIRE(mock.readString() == arduino::String("World\n"));
  }
  WHEN ("the stream contains a Windows (CRLF) terminated line")
  {
    char buf[32] = {0};
    mock << "Hello\r\nWorld\r\n";
    REQUIRE(mock.readln(buf, sizeof(buf)) == strlen("Hello"));
    REQUIRE(strncmp(buf, "Hello", sizeof(buf)) == 0);
    REQUIRE(mock.readString() == arduino::String("World\r\n"));
  }
  WHEN ("the stream contains carriage returns inside the line")
  {
    char buf[32] = {0};
    mock << "a\rb\n";
    REQUIRE(mock.readln(buf, sizeof(buf)) == strlen("ab"));
    REQUIRE(strncmp(buf, "ab", sizeof(buf)) == 0);
  }
  WHEN ("the stream contains an empty line")
  {
    char buf[32] = {0};
    mock << "\n";
    REQUIRE(mock.readln(buf, sizeof(buf)) == 0);
    REQUIRE(strncmp(buf, "", sizeof(buf)) == 0);
  }
  WHEN ("the stream contains a line without a terminator")
  {
    char buf[32] = {0};
    mock << "Hello";
    REQUIRE(mock.readln(buf, sizeof(buf)) == -1);
    REQUIRE(strncmp(buf, "Hello", sizeof(buf)) == 0);
  }
  WHEN ("the line is longer than the buffer")
  {
    char buf[4] = {0};
    mock << "Hello\n";
    REQUIRE(mock.readln(buf, sizeof(buf)) == 3);
    REQUIRE(strncmp(buf, "Hel", sizeof(buf)) == 0);
    REQUIRE(mock.readln(buf, sizeof(buf)) == strlen("lo"));
    REQUIRE(strncmp(buf, "lo", sizeof(buf)) == 0);
  }
  WHEN ("the buffer length is zero")
  {
    char buf[32] = {0};
    REQUIRE(mock.readln(buf, 0) == -1);
  }
}

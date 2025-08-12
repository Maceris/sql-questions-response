#include <stdlib.h>
#include <string.h>

#include "unity.h"

#include "dbms.h"

void setUp(void) {}

void tearDown(void) {}

void test_simple_replace(void) {
	char* input = "SUBSTRING";
	char* expected = "SBSTR";

	char* result;
	result = string_replace(input, DBMS2, DBMS3);
	TEST_ASSERT_TRUE(0 == strncmp(result, expected, strlen(expected)));
	free(result);
	result = NULL;

	input = "SBSTR";
	expected = "SUBSTRING";
	result = string_replace(input, DBMS3, DBMS2);
	TEST_ASSERT_TRUE(0 == strncmp(result, expected, strlen(expected)));
	free(result);
	result = NULL;

	input = " SUBSTRING";
	expected = " SBSTR";
	result = string_replace(input, DBMS2, DBMS3);
	TEST_ASSERT_TRUE(0 == strncmp(result, expected, strlen(expected)));
	free(result);
	result = NULL;

	input = "SUBSTRING ";
	expected = "SBSTR ";
	result = string_replace(input, DBMS2, DBMS3);
	TEST_ASSERT_TRUE(0 == strncmp(result, expected, strlen(expected)));
	free(result);
}

void test_near_match(void) {
	char* input = "SELECT NEARSUBSTRING(\"foo\", 1, 3) AS bar, SUBSTRING2(\"foo\", 2, 4) AS baz FROM foo;";

	char* result;
	result = string_replace(input, DBMS2, DBMS3);

	TEST_ASSERT_TRUE(0 == strncmp(result, input, strlen(input)));
	free(result);
}

void test_smaller_result(void) {
	char* input = "SELECT SUBSTRING(\"foo\", 1, 3) AS bar, SUBSTRING(\"foo\", 2, 4) AS baz FROM foo;";
	char* expected = "SELECT SBSTR(\"foo\", 1, 3) AS bar, SBSTR(\"foo\", 2, 4) AS baz FROM foo;";

	char* result;
	result = string_replace(input, DBMS2, DBMS3);

	TEST_ASSERT_TRUE(0 == strncmp(result, expected, strlen(expected)));
	free(result);
}

void test_larger_result(void) {
	char* input = "SELECT SUBSTR(\"foo\", 1, 3) AS bar, SUBSTR(\"foo\", 2, 4) AS baz FROM foo;";
	char* expected = "SELECT SUBSTRING(\"foo\", 1, 3) AS bar, SUBSTRING(\"foo\", 2, 4) AS baz FROM foo;";

	char* result;
	result = string_replace(input, DBMS1, DBMS2);

	TEST_ASSERT_TRUE(0 == strncmp(result, expected, strlen(expected)));
	free(result);
}

void test_no_replacement_needed(void) {
	char* input = "SELECT SUBSTRING(\"foo\", 1, 3) AS bar, SUBSTRING(\"foo\", 2, 4) AS baz FROM foo;";

	char* result;
	result = string_replace(input, DBMS2, DBMS2);

	TEST_ASSERT_TRUE(0 == strncmp(result, input, strlen(input)));
	// It's a copy
	TEST_ASSERT_FALSE(input == result);
	free(result);
	result = NULL;

	input = "SELECT bar, baz FROM foo;";
	result = string_replace(input, DBMS3, DBMS1);
	TEST_ASSERT_TRUE(0 == strncmp(result, input, strlen(input)));
	free(result);
}

void test_null_inputs(void) {
	char* input = "SELECT * FROM foo;";

	char* result;
	result = string_replace(NULL, DBMS1, DBMS1);
	TEST_ASSERT_EQUAL_PTR(NULL, result);

	result = string_replace(input, 5, 6);
	TEST_ASSERT_EQUAL_PTR(NULL, result);
}

int main(void) {
	UNITY_BEGIN();

	RUN_TEST(test_simple_replace);
	RUN_TEST(test_near_match);
	RUN_TEST(test_smaller_result);
	RUN_TEST(test_larger_result);
	RUN_TEST(test_no_replacement_needed);
	RUN_TEST(test_null_inputs);

	return UNITY_END();
}
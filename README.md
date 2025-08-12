# About

## Prompt 1

Different data base engines have different definitions for string manipulation functions such as getting a substring for example. Supposing that DBMS1 uses substr, DBMS2 uses substring, and DBMS3 uses sbstr, can you write a function using C that would take a query and the DBMS as a parameter and rebuild the query using the adequate function for that particular engine?

Assumptions:

* Strings are encoded as C-style null-terminated strings
* The queries are a reasonable size (e.g. < 1MB)
* SQL functions (at least the substring ones in question) are in uppercase and should remain that way
* There is a fixed set of DBMS's and associated function names, they can be hardcoded, and the DBMS type will be provided from that fixed list
* Only one function name needs to be replaced at a time
* We will not have to replace a large number of function names, or structurally change the query (i.e. reorder or change function arguments)
* The function name is replaced only if it is an entire word. For example, if we are looking for "substr" then it would not change "substring" or "mysubstr"
* The function name will not be found in strings or comments, or at least we don't care about preserving the name in those cases
* If the target database uses the same name as what we provide, the query does not need to be changed

The actual function is `string_replace`, defined at the bottom of `/src/dbms.c`.

## Prompt 2

Using the Microsoft ODBC API Reference please find the issues with the following c based odbc demo application.

MS ODBC API reference:

https://learn.microsoft.com/en-us/sql/odbc/reference/syntax/odbc-api-reference?view=sql-server-ver16


The odbc demo and responses are stored under `prompt_2` as `odbcdemo.c` and `issues.txt` respectively.


## Cloning Project

This project uses Unity for unit testing, to properly check out the project a recursive clone is required.

`git clone --recursive https://github.com/Maceris/sql-questions-response.git`

## Building

The project can be created by running either `generate-project.bat` or `generate-project.sh`, and will be located in the `/bin` directory.
If Visual Studio is installed, a project will be created and can be used to build.

## Testing

Once built, there will be a QueriesTest.exe under /bin/Debug (by default) that will run the unit tests and print results.

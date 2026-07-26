#include "TestFramework.h"

// Each *Tests.cpp translation unit self-registers its cases via static
// Registrar objects; main just runs everything and returns a non-zero exit code
// on any failure so CTest reports the result correctly.
int main()
{
    return ::titan::test::runAll();
}

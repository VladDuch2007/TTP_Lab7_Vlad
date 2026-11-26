#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>

void throwNumber() { throw 42; }
void throwString() { throw std::string("Unsafe exception type"); }
void throwStandard() { throw std::invalid_argument("Bad argument"); }

void demonstrateSlicing() {
    try { throw std::invalid_argument("Original derived exception"); }
    catch (const std::exception& ex) { throw ex; } // Intentional object slicing.
}
void demonstrateCorrectRethrow() {
    try { throw std::invalid_argument("Original derived exception"); }
    catch (const std::exception&) { throw; }
}
int main() {
    try { throwNumber(); }
    catch (const std::exception&) { std::cout << "Unexpected standard catch\n"; }
    catch (...) { std::cout << "int: caught by catch(...)\n"; }

    try { throwString(); }
    catch (const std::exception&) { std::cout << "Unexpected standard catch\n"; }
    catch (...) { std::cout << "string: caught by catch(...)\n"; }

    try { throwStandard(); }
    catch (const std::exception& ex) { std::cout << "standard: " << ex.what() << '\n'; }

    try { demonstrateSlicing(); }
    catch (const std::invalid_argument&) { std::cout << "Unexpected derived catch\n"; }
    catch (const std::exception&) { std::cout << "throw ex: base std::exception\n"; }

    try { demonstrateCorrectRethrow(); }
    catch (const std::invalid_argument&) { std::cout << "throw: derived invalid_argument\n"; }
    catch (const std::exception&) { std::cout << "Unexpected base catch\n"; }
    return 0;
}

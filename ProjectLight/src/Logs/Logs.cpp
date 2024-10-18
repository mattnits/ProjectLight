#include <iostream>
#include "Logs.h"

void Logs::CreateLog(std::string msg, Verbosity verb) {
    switch (verb)
    {
    case Warning:
        std::cout << "-- Warning --: " << msg << "\n";
        break;
    case Error:
        std::cout << "!!!!! Error !!!!!: " << msg << "\n";
        break;
    case Data:
        std::cout << msg << "\n";
        break;
    default:
        std::cout << "Info: " << msg << "\n";
        break;
    }
}
#include <string>
#pragma once
using namespace std;
class patient {
public:
    int Id;
    string FullName;
    enum Severity
    {
    LOW,
    MEDIUM,
    HIGH
    };
    Severity severity;
    int ArrivalTime;
};

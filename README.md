# Themealdb
api for themealdb.com free recipe site and database
# main
```cpp
#include "Themealdb.h"
#include <iostream>

int main() {
   Themealdb api;

    auto categories = api.meal_categories().then([](json::value result) {
        std::cout << result<< std::endl;
    });
    categories.wait();
    
    return 0;
}
```

# Launch (your script)
```
g++ -std=c++11 -o main main.cpp -lcpprest -lssl -lcrypto -lpthread -lboost_system -lboost_chrono -lboost_thread
./main
```

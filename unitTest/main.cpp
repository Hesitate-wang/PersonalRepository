#include <iostream>
#include "common_tools/timer/timer.h"

using namespace common_tools;
void timerTest(long long n){
    long long ans = 1;
    for(int i = 1; i <= n; ++i){
        ans *= n;
    }
    std::cout << ans << std::endl;
}
int main(){
    Timer clock("timer-test");
    long long n = 10;
    timerTest(n);
    double elapsed_ms = clock.elapsed_ns();
    std::cout << "time elapsed: " << elapsed_ms << "ms" << std::endl;
}
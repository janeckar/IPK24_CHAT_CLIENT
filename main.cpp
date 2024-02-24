#include <iostream>
#include "include/Str.h"
using namespace std;

int main() {
  std::string hello = "Hello World!";
  cout << str::to_upper(hello) << endl;
  return 0;
}

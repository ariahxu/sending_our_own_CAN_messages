
#include <iostream> // For console output (e.g., "Hello World !")
#include <cmath> // For round()
using namespace std;

int rads_to_int(double rads) {
  double rad_per_sec = rads/0.0018315;
  cout << rad_per_sec << " rad/s\n";
  int output = round(rad_per_sec);
  cout << "Integer before conversion: " << output << endl;
  return output;
};

int main() {
  double rads = 0;
  cout << "Enter your radian(s) within 0-60: ";
  cin >> rads;
  int num = rads_to_int(rads);
  std::cout << "The integer in hexadecimal is " << std::hex << num << std::endl;
};
  

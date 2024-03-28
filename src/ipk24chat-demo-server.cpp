/* * * * * * * * * * * * * * * * * * * *
 * author: Radek Janečka               *
 * email: xjanec34@stud.fit.vutbr.cz   *
 * created: 28. 2. 2024                *
 * * * * * * * * * * * * * * * * * * * */

#include <csignal>
#include "../include/helpful_functions.h"


bool wasSigint = false;

int main(int argc, char* argv[]){
  // main body
  signal(SIGINT, signalHandler);

  Args args = parse_server_args(argc, argv);




  return 0;
}
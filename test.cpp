#include "fork/projects/manager/src/MineInstall.hpp"
int main(int argc,char**){auto msg=mine::install(argc>1);puts(msg.c_str());return !msg.empty();}

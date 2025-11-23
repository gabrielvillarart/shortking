#include "application.hpp"

int main(int argc, char* argv[])
{
    shortking_application application;

    int result = 0;

    result = application.parse_cli_arguments(argc, argv);
    if(result) return result;
    
    result = application.setup_web_application();
    if(result) return result;
    
    result = application.run_web_application();
    if(result) return result;

    return result;
}
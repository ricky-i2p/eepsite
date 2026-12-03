#include "crow.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <array>
#include <vector>


// Get the SHA-256 signature of soucre-code of eepsite for the portfolio homepage
std::string get_sha256(const std::string& filename)
{
    // 1. Define the directories to search in order of priority
    std::vector<std::string> search_dirs = { "./", "static/source-code/eepsite/v2.0/" } ;

    // 2. Define the naming variations to look for
    std::string extension = filename.substr(filename.find_last_of('.')) ;
    std::string version = filename.substr(0, filename.find_last_of('.')) ;

    // Create the version string without the 'v' for GitHub
    std::string version_no_v = version ;
    if (!version.empty() && version[0] == 'v')
        version_no_v = version.substr(1) ;


    // v2.0.tar.gz (Eepsite/Onion), eepsite-v2.0.tar.gz (GitLab/Codeberg), eepsite-2.0.tar.gz (GitHub)
    std::vector<std::string> name_variants = { filename, "eepsite-" + version + extension, "eepsite-" + version_no_v + extension } ;


    for (const std::string& dir : search_dirs)
    {
        for (const std::string& variant : name_variants)
        {
            std::string path = dir + variant ;

            std::ifstream f(path.c_str()) ;
            if (f.good())
            {
                // Redirect stderr to stdout (2>&1) to capture system errors
                std::string cmd = "sha256sum " + path + " 2>&1" ;
                FILE *pipe = popen(cmd.c_str(), "r") ;

                if (!pipe) 
                    continue ;

                std::array<char, 4096> buffer{} ;
                std::string output ;

                while (fgets(buffer.data(), static_cast<int>(buffer.size()), pipe))
                    output += buffer.data() ;

                pclose(pipe) ;

                if (!output.empty() && output.find("No such file") == std::string::npos)
                {
                    std::istringstream iss(output) ;
                    std::string hash ;

                    iss >> hash ;
                    return hash ;
                }
            }
        }
    }

    return "Unable to get SHA-256 signature..." ;
}



int main(int argc, char* argv[])
{
    crow::SimpleApp app ;

    // Default port
    int port = 8080 ;

    // Check if an argument was passed
    if (argc > 1)
    {
        std::string arg = argv[1] ;

        // Check if the argument starts with '--' (e.g., --5050)
        if (arg.substr(0, 2) == "--")
        {
            try
            {
                port = std::stoi(arg.substr(2)) ;
            }

            catch (...)
            {
                std::cerr << "Invalid port provided. Defaulting to 8080." << std::endl ;
            }
        }
    }


    CROW_ROUTE(app, "/")
    ([](){
        crow::mustache::context ctx ;

        ctx["sha_tar"] = get_sha256("v2.0.tar.gz") ;
        ctx["sha_zip"] = get_sha256("v2.0.zip") ;

        ctx["is_portfolio"] = true ;
        ctx["is_contact"] = false ;

        return crow::mustache::load("home.html").render(ctx) ;
    }) ;

    CROW_ROUTE(app, "/contact")
    ([](){
        crow::mustache::context ctx ;

        ctx["is_portfolio"] = false ;
        ctx["is_contact"] = true ;

        return crow::mustache::load("contact.html").render(ctx) ;
    }) ;

    CROW_ROUTE(app, "/privacy")
    ([]()
    {
        crow::mustache::context ctx ;

        return crow::mustache::load("privacy.html").render(ctx) ;
    }) ;

    CROW_ROUTE(app, "/terms")
    ([](){
        crow::mustache::context ctx ;

        return crow::mustache::load("terms.html").render(ctx) ;
    }) ;

    CROW_ROUTE(app, "/license")
    ([](){
        crow::mustache::context ctx ;

        return crow::mustache::load("license.html").render(ctx) ;
    }) ;

    CROW_ROUTE(app, "/xmr")
    ([](){
        crow::mustache::context ctx ;

        return crow::mustache::load("xmr.html").render(ctx) ;
    }) ;


    app.port(port).bindaddr("127.0.0.1").multithreaded().run() ;
}

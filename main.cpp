#include <iostream>
#include <string>
#include <vector>
#include <csignal>
#include <sys/ioctl.h>
#include <unistd.h>

int delay_ms = 250;
std::string CL = "\033[38;5;28m";
const std::string RESET = "\033[0m";
const std::string UP = "\033[13F";

volatile std::sig_atomic_t running = 1;

void handle_sigint(int){
    running = 0;
}

void draw(int shift, std::string tree, std::vector<int> colors){
    int colorId = 0;
    std::cout << CL << "\033[1m"; // Set color & bold
    for(char ch : tree){
        switch(ch){
            case '\t': // Horizontall shift
                std::cout << "\033[" << shift << "C";
                break;
            case '@':
            case '*': // Light
                std::cout << "\033[" << colors[colorId] << "m" << ch << CL;
                colorId++;
                break;
            default:
                std::cout << ch;
                break;
        }
    }
}

void shift_colors(std::vector<int>& colors){
    for(int i = 0; i < colors.size(); i++){
        colors[i]++;
        if (colors[i] == 97) colors[i] = 91;
    }
}



int main(int argc, char* argv[]){
    std::vector<std::string_view> args(argv + 1, argv + argc);
    std::signal(SIGINT, handle_sigint);
    
    const std::string tree =
        "\t              _*_\n"
        "\t            _jjill_\n"
        "\t          :-@-tj*lll:\n"
        "\t        +f*lljjll-@-ll*\n"
        "\t             ujllu\n"
        "\t          :f-@-jlljl:\n"
        "\t       _:jj*jjll-@-jll:_\n"
        "\t    +lf-@-ljllji*lll-@-lll*\n"
        "\t           .ll-@-lj.\n"
        "\t        .;j-@-l:llljf;.\n"
        "\t     ;jl:*jllljil-@-ljlll;\n"
        "\t  _::ft-@-jlj-@-llljli-@-l::_\n"
        "\tul-@-jljjjl-@-j^ll-@-llljljtllu\n"
        "\t             #:-:#";

    std::vector<int> colors = {
        93, 91, 96, 95, 93, 94, 91, 96, 95, 93, 91, 94,
        96, 95, 91, 93, 96, 94, 91, 95, 96, 93, 91
    };

    for (size_t i = 0; i < args.size(); i++){
        if (args[i] == "-h" || args[i] == "--help"){
            std::string text = 
            "use ctree\n"
            "   [--delay-d millisecond] - set animation delay\n"
            "   [--color-c <0-255>]     - set color :)\n";
            std::cout << text << std::endl;
            return 0;
        }
        if (args[i] == "-d" || args[i] == "--delay"){
            delay_ms = std::stoi(std::string(args[++i]));
        }
        if (args[i] == "-c" || args[i] == "--color"){
            int c = std::stoi(std::string(args[++i]));
            if(c > 0 && c < 256){
                CL = "\033[38;5;" + std::to_string(c) + "m";
            }
        }
    }

    struct winsize w;
    int dx = 0;
    int dy = 0;
    int pw = 0;
    int ph = 0;

    std::cout << "\033[?25l"; // Hide cursor

    while(running){
        ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);

        int cw = w.ws_col;
        int ch = w.ws_row;

        if (cw != pw || ch != ph){ // Window resize
            dx = (cw - 31) / 2;
            dy = (ch - 13) / 2;
            std::cout << "\033[2J\033[" << dy << ";1H"; // Cursor pos x=1, y=dy
        }

        pw = cw;
        ph = ch;

        shift_colors(colors);
        draw(dx, tree, colors); // Draw tree

        usleep(delay_ms * 1000);
        std::cout << UP;
    }
    std::cout << "\033[2J\033[H\033[?25h"; // After CTRL+C (clear, reset cursor, show cursor)
    return 0;
}


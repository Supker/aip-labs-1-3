#include "Converter.h"
#include "MassConverter.h"
#include <iostream>
#include <stdexcept>
#include <string>

void Help()
{
    std::cout << "BasicUT [--mode length|mass] --in <number> --ct <type>\n"
              << "length: 0=mm->m, 1=cm->m, 2=dm->m, 3=m->km\n"
              << "mass: 0=mg->g, 1=g->kg, 2=kg->t, 3=t->kg, 4=lb->kg\n";
}

int main(int argc, char* argv[])
{
    try
    {
        std::string mode = "length";
        double val = 0;
        int ct = -1;
        bool hasVal = false, hasType = false, hasMode = false;
        for (int i = 1; i < argc; ++i)
        {
            std::string arg = argv[i];
            if (arg == "--help") { Help(); return 0; }
            if (i + 1 == argc) throw std::invalid_argument("Missing value: " + arg);
            std::string text = argv[++i];
            std::size_t used = 0;
            if (arg == "--in" && !hasVal)
            {
                val = std::stod(text, &used);
                if (used != text.size()) throw std::invalid_argument("Invalid number");
                hasVal = true;
            }
            else if (arg == "--ct" && !hasType)
            {
                ct = std::stoi(text, &used);
                if (used != text.size()) throw std::invalid_argument("Invalid type");
                hasType = true;
            }
            else if (arg == "--mode" && !hasMode) { mode = text; hasMode = true; }
            else throw std::invalid_argument("Unknown or duplicate argument: " + arg);
        }
        if (!hasVal || !hasType) throw std::invalid_argument("--in and --ct are required");
        double res;
        if (mode == "length")
            res = NConverter::Convert(val, static_cast<NConverter::EConversionType>(ct));
        else if (mode == "mass")
            res = NMassConverter::Convert(val, static_cast<NMassConverter::EMassConversionType>(ct));
        else throw std::invalid_argument("Unknown mode: " + mode);
        std::cout << val << " -> " << res << '\n';
        return 0;
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << '\n';
        Help();
        return 1;
    }
}

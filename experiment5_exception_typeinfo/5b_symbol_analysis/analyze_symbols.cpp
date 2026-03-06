#include <iostream>
#include <string>
#include <cstdlib>

void analyzeLibrary(const std::string& libName, const std::string& description) {
    std::cout << "\n=== " << description << " ===" << std::endl;
    std::cout << "Library: " << libName << std::endl;
    
    // Check if library exists
    std::string checkCmd = "test -f " + libName;
    if (system(checkCmd.c_str()) != 0) {
        std::cout << "ERROR: Library " << libName << " not found!" << std::endl;
        return;
    }
    
    std::cout << "\n--- Static Symbol Table ---" << std::endl;
    std::string nmCmd = "nm " + libName + " | grep '_ZTI.*Exception' | head -10";
    int result = system(nmCmd.c_str());
    if (result != 0) {
        std::cout << "No typeinfo symbols found in static table" << std::endl;
    }
    
    std::cout << "\n--- Dynamic Symbol Table ---" << std::endl;
    std::string nmDCmd = "nm -D " + libName + " | grep '_ZTI.*Exception' | head -10";
    result = system(nmDCmd.c_str());
    if (result != 0) {
        std::cout << "No typeinfo symbols found in dynamic table" << std::endl;
    }
    
    std::cout << "\n--- All TypeInfo Symbols (Static) ---" << std::endl;
    std::string allTiCmd = "nm " + libName + " | grep '_ZTI' | wc -l";
    std::cout << "Total typeinfo symbols: ";
    system(allTiCmd.c_str());
    
    std::cout << "\n--- All TypeInfo Symbols (Dynamic) ---" << std::endl;
    std::string allTiDCmd = "nm -D " + libName + " | grep '_ZTI' | wc -l";
    std::cout << "Total dynamic typeinfo symbols: ";
    system(allTiDCmd.c_str());
    
    std::cout << "\n--- Symbol Type Analysis ---" << std::endl;
    std::string symbolTypeCmd = "nm " + libName + " | grep '_ZTI.*Exception' | cut -c18-18 | sort | uniq -c";
    std::cout << "Symbol type distribution:" << std::endl;
    system(symbolTypeCmd.c_str());
}

void showSymbolTypeLegend() {
    std::cout << "\n=== Symbol Type Legend ===" << std::endl;
    std::cout << "d = Local data symbol (hidden)" << std::endl;
    std::cout << "V = Weak global symbol (visible)" << std::endl;
    std::cout << "g = Global symbol" << std::endl;
    std::cout << "U = Undefined symbol (needs resolution)" << std::endl;
    std::cout << "w = Weak symbol" << std::endl;
}

void analyzeSpecificSymbols() {
    std::cout << "\n=== Detailed Symbol Analysis ===" << std::endl;
    
    const char* symbols[] = {
        "_ZTI13BasicException",
        "_ZTI17TemplateExceptionIiE", 
        "_ZTI16DiamondException",
        "_ZTI5BaseA",
        "_ZTI5BaseB"
    };
    
    const char* libraries[] = {
        "libhidden_symbols.so",
        "libvisible_symbols.so"
    };
    
    for (const char* lib : libraries) {
        std::cout << "\n--- " << lib << " ---" << std::endl;
        for (const char* symbol : symbols) {
            std::string cmd = "nm " + std::string(lib) + " | grep " + symbol + " || echo 'Symbol not found: " + symbol + "'";
            system(cmd.c_str());
        }
    }
}

int main() {
    std::cout << "Exception TypeInfo Symbol Visibility Analysis" << std::endl;
    std::cout << "=============================================" << std::endl;
    
    analyzeLibrary("libhidden_symbols.so", "Hidden Symbols Library Analysis");
    analyzeLibrary("libvisible_symbols.so", "Visible Symbols Library Analysis");
    
    analyzeSpecificSymbols();
    showSymbolTypeLegend();
    
    std::cout << "\n=== Summary ===" << std::endl;
    std::cout << "Compare the symbol types between hidden and visible libraries:" << std::endl;
    std::cout << "- Hidden library should show 'd' (local) symbols" << std::endl;
    std::cout << "- Visible library should show 'V' (weak global) symbols" << std::endl;
    std::cout << "- Dynamic symbol tables should differ significantly" << std::endl;
    
    return 0;
}
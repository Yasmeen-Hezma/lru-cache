#include <iostream>
#include "LRUCache.h"

// TIP To <b>Run</b> code, press <shortcut actionId="Run"/> or click the <icon src="AllIcons.Actions.Execute"/> icon in the gutter.

int main() {
    // TIP Press <shortcut actionId="RenameElement"/> when your caret is at the <b>lang</b> variable name to see how CLion can help you rename it.
    LRUCache cache(2);

    cache.put(1, 10);
    cache.put(2, 20);
    auto value = cache.get(1);
    if (value.has_value()) {
        std::cout << value.value() << std::endl;
    }
    value = cache.get(2);
    if (value.has_value()) {
        std::cout << value.value() << std::endl;
    }


    return 0;
    // TIP See CLion help at <a href="https://www.jetbrains.com/help/clion/">jetbrains.com/help/clion/</a>. Also, you can try interactive lessons for CLion by selecting 'Help | Learn IDE Features' from the main menu.
}

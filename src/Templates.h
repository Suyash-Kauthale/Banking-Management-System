#ifndef TEMPLATES_H
#define TEMPLATES_H

#include <vector>

// [Unit 6: Templates] Function template: one definition for a vector of pointers to ANY type.
// The compiler makes one version per type used (Bank: Account* and User*).
// A template must be fully written in the header.
template <class T>
void deleteAll(std::vector<T*>& list) {
    for (int i = 0; i < (int)list.size(); i++) {
        delete list[i];
    }
    list.clear();
}

#endif

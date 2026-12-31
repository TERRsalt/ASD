#include <string>
#include <vector>
#include <array>
#include <print>

namespace scc {
static std::vector<std::array<unsigned, 2>> kosaraju(const std::vector<std::vector<unsigned>> &vertices,
        const int verticesSize) {
    std::vector<std::array<unsigned, 2>> df(verticesSize, {0, 0});
    std::vector<bool> visited(verticesSize, false);
    std::vector<unsigned> stack;
    
    int index = 0;
    std::vector<unsigned> subindexes(verticesSize, 0);

    unsigned iteration = 1;
        for (int index = 0; index < verticesSize; index++) {
            if (visited[index]) continue;
            
            stack.push_back(index + 1);
            
            while (!stack.empty()) {
                const unsigned currentElement = stack.back();

                if (!visited[currentElement - 1]) {
                    visited[currentElement - 1] = true;
                    df[currentElement - 1][0] = iteration;
                    iteration++;
                }
                
                if (subindexes[currentElement - 1] < vertices[currentElement - 1].size()) {
                    const unsigned nextIndex = vertices[currentElement - 1][subindexes[currentElement - 1]];
                    subindexes[currentElement - 1]++;
                    if (!visited[nextIndex - 1]) stack.push_back(nextIndex);
                }
                else {
                    df[currentElement - 1][1] = iteration;
                    iteration++;
                    stack.pop_back();
                }
            }
        }

        return df;
    }

inline void problem2(const std::string &inputPath, const std::string &outputPath) {
    std::vector<std::vector<unsigned>> vertices = {
        {1},
        {1, 3},
        {2},
        {3, 8},
        {1, 6},
        {2, 5},
        {3, 4, 6},
        {7}
    };

    std::vector<std::array<unsigned, 2>> df = kosaraju(vertices, vertices.size());

    for (int i = 0; i < vertices.size(); i++) std::println("d: {}, f: {}", df[i][0], df[i][1]);
}
}
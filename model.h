#if !defined(MODEL_H)
#define MODEL_H
#include <vector>
#include <array>
#include <string>
// #define srd:
class model
{
private:
    /* data */
    std::vector<std::array<float,3>> vertices;
    std::vector<std::array<float,2>> tex_uv;
    std::vector<std::array<float,3>> normal;
    std::vector<std::array<int,3>> indices_v;
    std::vector<std::array<int,3>> indices_n;
    std::vector<std::array<int,3>> indices_t;
public:
    model(const std::string obj_path);
    ~model();
    std::vector<std::array<float,3>> getVerice(){
        return vertices;
    }
    std::vector<std::array<int,3>> getIndicesV(){
        return indices_v;
    }
};


#endif // MODEL_H

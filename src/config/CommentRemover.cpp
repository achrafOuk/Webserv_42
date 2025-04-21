#include "CommentRemover.hpp"
#include <string>

void CommentRemover::remove_comment(std::string& line)
{
    size_t comment_pos = 0;
    comment_pos  = line.find("#");
    if (comment_pos != std::string::npos)
        line.erase(comment_pos);
    if (line.size() -2 && line[line.size() -2] == '\n')
        line[line.size() -2] = '\0';
    // size_t nl_place = 0;
    // remove new_line
    // line.replace(0, line.size(), "\n")
}

#include "post.h"
#include <stdlib.h>
#include <string.h>

Post* createPost(char* username, char* caption) {
    Post* newPost = (Post*)malloc(sizeof(Post));
    if (!newPost) {
        return NULL;
    }
    newPost->username = strdup(username);
    newPost->caption = strdup(caption);
    newPost->comments = NULL;
    newPost->next = NULL;
    newPost->prev = NULL;
    return newPost;
}

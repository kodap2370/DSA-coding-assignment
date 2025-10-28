#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "platform.h"

#define MAX_LINE 1024

void printPost(Post* post) {
    if (post) {
        printf("%s %s\n", post->username, post->caption);
    } else {
        printf("Post does not exist.\n");
    }
}

void printAllComments(Comment* comments) {
    if (!comments) {
        return;
    }
    
    Comment* reversedComments[1000];
    int count = 0;
    Comment* temp = comments;
    while(temp) {
        reversedComments[count++] = temp;
        temp = temp->next;
    }

    for (int i = count - 1; i >= 0; i--) {
        Comment* c = reversedComments[i];
        printf("%s %s\n", c->username, c->content);
        
        Reply* reversedReplies[1000];
        int r_count = 0;
        Reply* r_temp = c->replies;
        while(r_temp) {
            reversedReplies[r_count++] = r_temp;
            r_temp = r_temp->next;
        }
        
        for (int j = r_count - 1; j >= 0; j--) {
            Reply* r = reversedReplies[j];
            printf("%s %s\n", r->username, r->content);
        }
    }
}
void print_command_help() {
    printf("--- Social Media Platform Command List ---\n");
    printf("Note: Arguments like <username> or <caption_no_spaces> must not contain spaces.\n\n");
    printf("  create_platform\n");
    printf("  add_post <username> <caption_no_spaces>\n");
    printf("  delete_post <n_recent_index>\n");
    printf("  view_post <n_recent_index>\n");
    printf("  current_post\n");
    printf("  next_post\n");
    printf("  previous_post\n");
    printf("  add_comment <username> <content_no_spaces>\n");
    printf("  delete_comment <n_recent_index>\n");
    printf("  view_comments\n");
    printf("  add_reply <username> <content_no_spaces> <n_recent_comment_index>\n");
    printf("  delete_reply <n_recent_comment_index> <n_recent_reply_index>\n");
    printf("  exit\n");
    printf("------------------------------------------\n");
}

char* readString() {
    char buffer[MAX_LINE];
    if (scanf("%s", buffer) == 1) {
        return strdup(buffer);
    }
    return NULL;
}

int main() {
    char command[50];
    print_command_help();
    
    while (scanf("%s", command) == 1) {
        if (strcmp(command, "create_platform") == 0) {
            createPlatform();
        } else if (strcmp(command, "add_post") == 0) {
            char* user = readString();
            char* cap = readString();
            if (user && cap) {
                addPost(user, cap);
                free(user);
                free(cap);
            }
        } else if (strcmp(command, "delete_post") == 0) {
            int n;
            scanf("%d", &n);
            if (!deletePost(n)) {
                printf("Post %d does not exist.\n", n);
            }
        } else if (strcmp(command, "view_post") == 0) {
            int n;
            scanf("%d", &n);
            Post* post = viewPost(n);
            printPost(post);
        } else if (strcmp(command, "current_post") == 0) {
            Post* post = currPost();
            printPost(post);
        } else if (strcmp(command, "next_post") == 0) {
            Post* post = nextPost();
            printPost(post);
        } else if (strcmp(command, "previous_post") == 0) {
            Post* post = previousPost();
            printPost(post);
        } else if (strcmp(command, "add_comment") == 0) {
            char* user = readString();
            char* content = readString();
            if (user && content) {
                if (!addComment(user, content)) {
                    printf("Failed to add comment. No post is being viewed.\n");
                }
                free(user);
                free(content);
            }
        } else if (strcmp(command, "delete_comment") == 0) {
            int n;
            scanf("%d", &n);
            if (!deleteComment(n)) {
                printf("Comment %d does not exist.\n", n);
            }
        } else if (strcmp(command, "view_comments") == 0 || strcmp(command, "view_all_comments") == 0) {
            Comment* comments = viewComments();
            printAllComments(comments);
        } else if (strcmp(command, "add_reply") == 0) {
            char* user = readString();
            char* content = readString();
            int n;
            scanf("%d", &n);
            if (user && content) {
                if (!addReply(user, content, n)) {
                    printf("Failed to add reply. Comment %d does not exist.\n", n);
                }
                free(user);
                free(content);
            }
        } else if (strcmp(command, "delete_reply") == 0) {
            int n, m;
            scanf("%d", &n);
            scanf("%d", &m);
            if (!deleteReply(n, m)) {
                printf("Reply %d on comment %d does not exist.\n", m, n);
            }
        } else {
            char buffer[MAX_LINE];
            fgets(buffer, MAX_LINE, stdin);
        }
    }
    
    return 0;
}

#include "platform.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

Platform* socialMediaPlatform = NULL;

Platform* createPlatform() {
    if (socialMediaPlatform == NULL) {
        socialMediaPlatform = (Platform*)malloc(sizeof(Platform));
        if (socialMediaPlatform) {
            socialMediaPlatform->postsHead = NULL;
            socialMediaPlatform->postsTail = NULL;
            socialMediaPlatform->lastViewedPost = NULL;
            socialMediaPlatform->postCount = 0;
        }
    }
    return socialMediaPlatform;
}

bool addPost(char* username, char* caption) {
    if (!socialMediaPlatform) return false;
    Post* newPost = createPost(username, caption);
    if (!newPost) return false;

    if (socialMediaPlatform->postsHead == NULL) {
        socialMediaPlatform->postsHead = newPost;
        socialMediaPlatform->postsTail = newPost;
    } else {
        newPost->next = socialMediaPlatform->postsHead;
        socialMediaPlatform->postsHead->prev = newPost;
        socialMediaPlatform->postsHead = newPost;
    }
    socialMediaPlatform->postCount++;
    socialMediaPlatform->lastViewedPost = newPost;
    return true;
}

static Post* getNthRecentPost(int n) {
    if (!socialMediaPlatform || n <= 0 || n > socialMediaPlatform->postCount) {
        return NULL;
    }
    Post* current = socialMediaPlatform->postsHead;
    for (int i = 1; i < n && current != NULL; i++) {
        current = current->next;
    }
    return current;
}

static void freeReplies(Reply* head) {
    while (head) {
        Reply* temp = head;
        head = head->next;
        free(temp->username);
        free(temp->content);
        free(temp);
    }
}

static void freeComments(Comment* head) {
    while (head) {
        Comment* temp = head;
        head = head->next;
        freeReplies(temp->replies);
        free(temp->username);
        free(temp->content);
        free(temp);
    }
}

bool deletePost(int n) {
    if (!socialMediaPlatform || n <= 0 || n > socialMediaPlatform->postCount) {
        return false;
    }
    Post* postToDelete = getNthRecentPost(n);
    if (!postToDelete) return false;

    if (postToDelete->prev) {
        postToDelete->prev->next = postToDelete->next;
    } else {
        socialMediaPlatform->postsHead = postToDelete->next;
    }

    if (postToDelete->next) {
        postToDelete->next->prev = postToDelete->prev;
    } else {
        socialMediaPlatform->postsTail = postToDelete->prev;
    }

    if (socialMediaPlatform->lastViewedPost == postToDelete) {
        socialMediaPlatform->lastViewedPost = socialMediaPlatform->postsHead;
    }

    freeComments(postToDelete->comments);
    free(postToDelete->username);
    free(postToDelete->caption);
    free(postToDelete);

    socialMediaPlatform->postCount--;
    if (socialMediaPlatform->postCount == 0) {
        socialMediaPlatform->lastViewedPost = NULL;
    }
    return true;
}

Post* viewPost(int n) {
    Post* post = getNthRecentPost(n);
    if (post) {
        socialMediaPlatform->lastViewedPost = post;
    }
    return post;
}

Post* currPost() {
    if (!socialMediaPlatform) return NULL;
    if (socialMediaPlatform->lastViewedPost == NULL) {
        socialMediaPlatform->lastViewedPost = socialMediaPlatform->postsHead;
    }
    return socialMediaPlatform->lastViewedPost;
}

Post* nextPost() {
    if (!socialMediaPlatform || !socialMediaPlatform->lastViewedPost) {
        return NULL;
    }
    Post* next = socialMediaPlatform->lastViewedPost->next;
    if (next) {
        socialMediaPlatform->lastViewedPost = next;
        return next;
    }
    return socialMediaPlatform->lastViewedPost;
}

Post* previousPost() {
    if (!socialMediaPlatform || !socialMediaPlatform->lastViewedPost) {
        return NULL;
    }
    Post* prev = socialMediaPlatform->lastViewedPost->prev;
    if (prev) {
        socialMediaPlatform->lastViewedPost = prev;
        return prev;
    }
    return socialMediaPlatform->lastViewedPost;
}

bool addComment(char* username, char* content) {
    Post* post = currPost();
    if (!post) return false;

    Comment* newComment = createComment(username, content);
    if (!newComment) return false;

    newComment->next = post->comments;
    post->comments = newComment;
    return true;
}

static Comment* getNthRecentComment(Post* post, int n) {
    if (!post || n <= 0) return NULL;
    Comment* current = post->comments;
    for (int i = 1; i < n && current != NULL; i++) {
        current = current->next;
    }
    return current;
}

bool deleteComment(int n) {
    Post* post = currPost();
    if (!post || !post->comments || n <= 0) return false;

    Comment* toDelete = NULL;
    if (n == 1) {
        toDelete = post->comments;
        post->comments = toDelete->next;
    } else {
        Comment* prev = getNthRecentComment(post, n - 1);
        if (prev && prev->next) {
            toDelete = prev->next;
            prev->next = toDelete->next;
        } else {
            return false;
        }
    }

    if (toDelete) {
        freeReplies(toDelete->replies);
        free(toDelete->username);
        free(toDelete->content);
        free(toDelete);
        return true;
    }
    return false;
}

Comment* viewComments() {
    Post* post = currPost();
    if (!post) return NULL;
    return post->comments;
}

bool addReply(char* username, char* content, int n) {
    Post* post = currPost();
    if (!post) return false;
    Comment* comment = getNthRecentComment(post, n);
    if (!comment) return false;

    Reply* newReply = createReply(username, content);
    if (!newReply) return false;

    newReply->next = comment->replies;
    comment->replies = newReply;
    return true;
}

static Reply* getNthRecentReply(Comment* comment, int m) {
    if (!comment || m <= 0) return NULL;
    Reply* current = comment->replies;
    for (int i = 1; i < m && current != NULL; i++) {
        current = current->next;
    }
    return current;
}

bool deleteReply(int n, int m) {
    Post* post = currPost();
    if (!post) return false;
    Comment* comment = getNthRecentComment(post, n);
    if (!comment || !comment->replies || m <= 0) return false;

    Reply* toDelete = NULL;
    if (m == 1) {
        toDelete = comment->replies;
        comment->replies = toDelete->next;
    } else {
        Reply* prev = getNthRecentReply(comment, m - 1);
        if (prev && prev->next) {
            toDelete = prev->next;
            prev->next = toDelete->next;
        } else {
            return false;
        }
    }

    if (toDelete) {
        free(toDelete->username);
        free(toDelete->content);
        free(toDelete);
        return true;
    }
    return false;
}

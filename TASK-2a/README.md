# 🧠 Social Media Platform Simulator

This project implements a **basic command-line social media platform simulator** in **C**.
It allows users to create a platform, add and delete posts, view posts sequentially, and add or delete comments and replies to posts.

---

## 📂 Project Structure

The project is organized into source files, header files, and a build system:

```
code/              # Contains all C source (.c) and header (.h) files
main.c             # Main entry point, handles user input and command dispatching
platform.c/.h      # Manages overall platform and post list
post.c/.h          # Defines Post data structure and related functions
comment.c/.h       # Defines Comment structure and related functions
reply.c/.h         # Defines Reply structure and related functions
obj/               # Contains compiled object files (.o)
makefile           # Build script for compiling the project
social_platform    # Final compiled executable
```

---

## ⚙️ How to Build

The project uses **gcc** and **make**.

### 🧩 Prerequisites

Ensure you have **gcc** (or **clang**) and **make** installed on your system.

### 🏗️ Compile

From the `TASK-2a/` directory, run:

```bash
make
```

This will:

* Compile all source files from the `code/` directory
* Place object files in the `obj/` directory
* Create the executable `social_platform` in the `TASK-2a/` directory

### 🧹 Clean

To remove the executable and all object files, run:

```bash
make clean
```

---

## ▶️ How to Run

After building, run the executable from the terminal:

```bash
./social_platform
```

Upon starting, the application will display a list of available commands.

---

## 💬 Commands

The platform operates via a set of simple commands.
**Note:** Arguments like `<username>` or `<content_no_spaces>` must **not contain spaces**.

| Command                                                             | Description                                                                |
| ------------------------------------------------------------------- | -------------------------------------------------------------------------- |
| `create_platform`                                                   | Initializes the social media platform.                                     |
| `add_post <username> <caption_no_spaces>`                           | Adds a new post (most recent first).                                       |
| `delete_post <n_recent_index>`                                      | Deletes the nth most recent post.                                          |
| `view_post <n_recent_index>`                                        | Views the nth most recent post.                                            |
| `current_post`                                                      | Displays the post currently being viewed.                                  |
| `next_post`                                                         | Moves view to the next (older) post.                                       |
| `previous_post`                                                     | Moves view to the previous (newer) post.                                   |
| `add_comment <username> <content_no_spaces>`                        | Adds a comment to the current post (most recent first).                    |
| `delete_comment <n_recent_index>`                                   | Deletes the nth most recent comment.                                       |
| `view_comments`                                                     | Displays all comments and replies for the current post (oldest to newest). |
| `add_reply <username> <content_no_spaces> <n_recent_comment_index>` | Adds a reply to the nth most recent comment.                               |
| `delete_reply <n_recent_comment_index> <n_recent_reply_index>`      | Deletes the mth most recent reply from the nth most recent comment.        |
| `exit`                                                              | Exits the application (e.g., `Ctrl+D`).                                    |

---

🧾 **End of Documentation**

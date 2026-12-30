CimplyConnect

A terminal-based social media app written in C, using a hash table, linked lists, BFS, DFS and file storage.

Features
Sign up and log in with email and password checks
View, edit and delete your profile
Search by name, phone or email
Send, accept and reject friend requests, and remove friends
Write posts and read your friends' posts
Friend suggestions: mutual friends first, then people from your region
View everyone connected to your network
Pick from numbered lists, and press 0 to go back
Data structures and algorithms
Concept	Used for
Hash table (chaining)	Finding a user by email at login
Linked list	Users, friends and friend requests
BFS	Finding friends of friends for suggestions
DFS	Listing your connected network
File handling	One file per user, one post file per user
Project structure
SocialMedia.c        main menu
API/const.h          structs and constants
API/find.h           input, hash table, linked list
API/read_write.h     saving and loading files
API/friend.h         friends, requests, BFS, DFS
API/core.h           sign up, login, profile, dashboard
users/               user data
posts/               user posts
Run

You need GCC (for example, MinGW-w64 on Windows).

bash
git clone https://github.com/Jiioon/CimplyConnect.git
cd CimplyConnect
gcc SocialMedia.c -o social
./social

On Windows Command Prompt, run social.exe instead of ./social.

Demo accounts

There are 20 demo accounts, listed in DEMO_ACCOUNTS.txt.

Email:    amina@demo.com
Password: Demo1234
Limitations
Passwords are hashed with djb2, which is fine for learning but not secure for real use.
Data is stored in plain text files.
Built for one user at a time on one computer.

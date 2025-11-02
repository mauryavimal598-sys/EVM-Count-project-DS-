#ifndef SLACODEHEADER_H
#define SLACODEHEADER_H

#ifdef __cplusplus
extern "C" {
#endif

#define MAXQUEUE 100
#define MAXLOG 5
#define HASHSIZE 50

// voter info
typedef struct {
    int voterID;
    char name[50];
    int age;
    char pancard[20];
    int constID;
    int hasVoted;
    int isCandidate;
} Voter;

// recent login
typedef struct {
    int voterID;
    char name[50];
} Login;

// linked list node
typedef struct VNode {
    Voter data;
    struct VNode *next;
} VNode;

// constituency tree node
typedef struct CNode {
    int constID;
    int count;
    struct CNode *left;
    struct CNode *right;
} CNode;

// hash table entry
typedef struct {
    int candID;
    int votes;
    int used;
} VoteEntry;

// externs
extern Voter voterQueue[MAXQUEUE];
extern int front, rear;

extern Login loginQueue[MAXLOG];
extern int cqFront, cqRear, cqCount;

extern VNode *voterHead;
extern CNode *constRoot;

extern VoteEntry hashTable[HASHSIZE];

// io
void readLine(char *buffer, int size);

// list
VNode* createVoterNode(Voter v);
VNode* findVoterNode(int id);
Voter* findVoter(int id);
int addVoter(Voter v);
int deleteVoter(int id);
int updateVoter(int id);
void showVoters();

// candidates
int isValidCandidate(int candID);
int setCandidate(int voterID, int flag);

// constituency
CNode* createConstNode(int constID);
CNode* insertConstNode(CNode *root, int constID);
CNode* findConstNode(CNode *root, int constID);
void incrementConst(int constID);
void decrementConst(int constID);
void showConst(CNode *root);
void showConstAll();

// queue
int isQueueEmpty();
int isQueueFull();
void enqueueVoter(Voter v);
void dequeueVoter();
void showQueue();
void voterQueueMenu();

// logins
void addLogin(Login l);
void showLogins();
void registerIfMissing(int id, Voter *out);

// votes
int hashFunc(int key);
void addVoteCount(int candID);
int getVoteCount(int candID, int *outVotes);
void showAllVotes();

// menus
void voterListMenu();
void constituencyMenu();
void voteMenu();

#ifdef __cplusplus
}
#endif

#endif

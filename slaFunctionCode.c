#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "slaCodeHeader.h"

// voter queue
Voter voterQueue[MAXQUEUE];
int front = -1;
int rear = -1;

// recent login
Login loginQueue[MAXLOG];
int cqFront = 0;
int cqRear = -1;
int cqCount = 0;

// read input
void readLine(char *buffer, int size) {
    if (fgets(buffer, size, stdin)) {
        size_t len = strlen(buffer);
        if (len && buffer[len - 1] == '\n') 
            buffer[len - 1] = '\0';
    }
    else buffer[0] = '\0';
}

// constituency tree
CNode *constRoot = NULL;

// create constituency
CNode* createConstNode(int id) {
    CNode *n = (CNode*)malloc(sizeof(CNode));
    n->constID = id;
    n->count = 0;
    n->left = NULL;
    n->right = NULL;
    return n;
}

// add constituency
CNode* insertConstNode(CNode *root, int id) {
    if (!root) 
        return createConstNode(id);

    if (id < root->constID)
        root->left  = insertConstNode(root->left, id);
    else if (id > root->constID) 
        root->right = insertConstNode(root->right, id);
    
    return root;
}


// find constituency
CNode* findConstNode(CNode *root, int id) {
    if (!root) 
        return NULL;
    if (id == root->constID) 
        return root;
    if (id < root->constID)  
        return findConstNode(root->left, id);
    return findConstNode(root->right, id);
}


// update constituency count
void incrementConst(int id) {
    if (id < 0) 
        return;                           
    constRoot = insertConstNode(constRoot, id);
    CNode *n = findConstNode(constRoot, id);
    if (n) 
        n->count++;
}

void decrementConst(int id) {
    if (id < 0) 
        return;                          
    CNode *n = findConstNode(constRoot, id);
    if (n && n->count > 0) 
        n->count--;
}


// show constituency
void showConst(CNode *root) {
    if (!root) 
        return;
    showConst(root->left);
    printf("ConstituencyID: %d | Voters: %d\n", root->constID, root->count);
    showConst(root->right);
}


// show all constituencies
void showConstAll() {
    if (!constRoot) {
        printf("No constituencies added.\n");
        return;
    }
    showConst(constRoot);
}


// hash table
VoteEntry hashTable[HASHSIZE];

// hash function return index where to store
int hashFunc(int key) {
    return key % HASHSIZE;
}

// add vote to candidate or increment vote
void addVoteCount(int candID) {
    int idx = hashFunc(candID);
    int start = idx;
    
    while (1) {
        //if no votes
        if (!hashTable[idx].used) {
            hashTable[idx].used = 1;
            hashTable[idx].candID = candID;
            hashTable[idx].votes = 1;
            return;
        }
        
        //if has votes
        if (hashTable[idx].candID == candID) {
            hashTable[idx].votes++;
            return;
        }
        
        //go to next index 
        idx = (idx + 1) % HASHSIZE;

        //if traversal complete but no space
        if (idx == start) {
            printf("Candidate storage full.\n");
            return;
        }
    }
}

// get vote count for candidate
int getVoteCount(int candID, int *noVotes) {
    int idx = hashFunc(candID);
    int start = idx;

    while (hashTable[idx].used) {
        if (hashTable[idx].candID == candID) {
            *noVotes = hashTable[idx].votes;
            return 1;
        }
        idx = (idx + 1) % HASHSIZE;
        if (idx == start) break;
    }
    
    Voter *v = findVoter(candID);
    if (v && v->isCandidate) {
        *noVotes = 0;
        return 1;
    }

    return 0;
}

// show votes
void showAllVotes() {
    int any = 0;
    for (int i = 0; i < HASHSIZE; i++) {
        if (hashTable[i].used) {
            printf("Candidate %d -> %d votes\n", hashTable[i].candID, hashTable[i].votes);
            any = 1;
        }
    }
    if (!any) 
        printf("No votes yet.\n");
}


// voter list
VNode *voterHead = NULL;

// create voter node
VNode* createVoterNode(Voter v) {
    VNode *n = (VNode*)malloc(sizeof(VNode));
    n->data = v;
    n->next = NULL;
    return n;
}

// find voter
Voter* findVoter(int id) {
    VNode *temp = voterHead;
    while (temp) {
        if (temp->data.voterID == id) 
            return &temp->data;
        temp = temp->next;
    }
    return NULL;
}

// add voter
int addVoter(Voter v) {
    if (findVoter(v.voterID)) {
        printf("Voter already exists.\n");
        return 0;
    }
    else if(v.age < 18 ){
        printf("Ineligible Voter Details.\n");
        return 0;
    }
    VNode *n = createVoterNode(v);
    n->next = voterHead;
    voterHead = n;
    
    if (v.constID >= 0) incrementConst(v.constID);

    printf("Added to Voter List: %s\n", v.name);
    return 1;
}

// delete voter
int deleteVoter(int id) {
    VNode *temp = voterHead;
    VNode *prev = NULL;

    while (temp) {
        if (temp->data.voterID == id) {
            if (prev) 
                prev->next = temp->next;
            else 
                voterHead = temp->next;

            decrementConst(temp->data.constID);
            free(temp);
            return 1;
        }
        prev = temp;
        temp = temp->next;
    }
    return 0;
}

// update voter
int updateVoter(int id) {

    Voter *v = findVoter(id);
    if (!v) {
        printf("Voter not found.\n");
        return 0;
    }

    char buf[100];

    printf("Update voter %d\n", id);

    printf("Name (%s): ", v->name);
    readLine(buf, sizeof(buf));
    if (strlen(buf)) 
        strcpy(v->name, buf);

    printf("Age (%d): ", v->age);
    int agetemp;
    scanf("%d", &agetemp);

    if(agetemp >= 18)
        v->age = agetemp;
    else{
        printf("Younger Than 18 not allowed to be a voter.\n");
        deleteVoter(id);
        return 0;
    }
    getchar();

    printf("PANCARD (%s): ", v->pancard);
    readLine(v->pancard, sizeof(v->pancard));

    printf("ConstituencyID (%d): ", v->constID);
    int newId;

    if (scanf("%d", &newId) == 1) {
        if (v->constID >= 0) 
            decrementConst(v->constID);
        v->constID = newId;
        incrementConst(v->constID);
    }
    getchar();


    printf("Is Candidate (0/1) (%d): ", v->isCandidate);
    int temp;
    scanf("%d", &temp);
    getchar();

    if(temp<0 || temp>1)
        printf("Invalid; Retained Previous Candidature.\n");
    else
        v->isCandidate = temp;

    printf("Updated.\n");
    return 1;
}

// show voters
void showVoters() {
    if (!voterHead) {
        printf("No registered voters.\n");
        return;
    }

    printf("\nID\tName\tAge\tPAN\tConstituency\tVoted\tCandidate\n");
    VNode *temp = voterHead;

    while (temp) {
        Voter *v = &temp->data;
        printf("%d\t%s\t%d\t%s\t%d\t\t%d\t%d\n",
               v->voterID,
               v->name,
               v->age,
               strlen(v->pancard) ? v->pancard : "-",
               v->constID,
               v->hasVoted,
               v->isCandidate);
        temp = temp->next;
    }
}

// candidate checks
int isValidCandidate(int candID) {
    Voter *v = findVoter(candID);
    if (!v) 
        return 0;
    return v->isCandidate ? 1 : 0;
}

int setCandidate(int voterID, int flag) {
    Voter *v = findVoter(voterID);
    if (!v) 
        return 0;
    v->isCandidate = flag;
    return 1;
}

// queue status
int isQueueEmpty() {
    return (front == -1 || front > rear);
}

int isQueueFull() {
    //if rear at 99(last) index
    return (rear == MAXQUEUE - 1);
}

// enqueue
void enqueueVoter(Voter v) {
    if (isQueueFull()) {
        printf("Queue full.\n");
        return;
    }

    if (front == -1) 
        front = 0;

    rear++;
    voterQueue[rear] = v;

    printf("Added %s (ID: %d) to queue.\n", v.name, v.voterID);
}

// cast vote
void castVote(Voter *v) {
    if (!v) 
        return;

    if (v->hasVoted) {
        printf("Already voted.\n");
        return;
    }

    while (1) {
        int candID;

        printf("Enter Candidate ID to vote: ");
        scanf("%d", &candID);
        getchar();

        if (!isValidCandidate(candID)) {
            printf("This ID is not a candidate. Try again.\n");
            continue;
        }

        addVoteCount(candID);
        v->hasVoted = 1;

        printf("%s (ID: %d) voted for Candidate %d\n", v->name, v->voterID, candID);
        break;
    }
}

// dequeue
void dequeueVoter() {
    if (isQueueEmpty()) {
        printf("Queue empty.\n");
        return;
    }

    Voter v = voterQueue[front];
    front++;

    Voter *mv = findVoter(v.voterID);
    if (mv) 
        castVote(mv);
    else 
        castVote(&v);
}

// show queue
void showQueue() {
    if (isQueueEmpty()) {
        printf("Queue empty.\n");
        return;
    }

    for (int i = front; i <= rear; i++) {
        printf("%d | %s | %d\n",
               voterQueue[i].voterID,
               voterQueue[i].name,
               voterQueue[i].constID);
    }
}

// add login
void addLogin(Login l) {
    cqRear = (cqRear + 1) % MAXLOG;
    loginQueue[cqRear] = l;

    if (cqCount < MAXLOG) cqCount++;
    else cqFront = (cqFront + 1) % MAXLOG;
}

// show logins
void showLogins() {
    if (!cqCount) {
        printf("No recent logins.\n");
        return;
    }
    printf("\n--- Recent Logins ---\n");
    for (int i = 0; i < cqCount; i++) {
        int idx = (cqRear - i + MAXLOG) % MAXLOG;
        printf("%d. %s (ID: %d)\n", i + 1, loginQueue[idx].name, loginQueue[idx].voterID);
    }
}

// register voter if not found
void registerIfMissing(int id, Voter *out) {
    Voter *found = findVoter(id);

    if (found) {
        *out = *found;
        return;
    }

    printf("Voter ID %d not found, register new? (y/n): ", id);
    char ch;
    scanf(" %c", &ch);
    getchar();

    if (ch != 'y' && ch != 'Y') {
        out->voterID = -1;
        return;
    }

    Voter v;
    v.voterID = id;

    printf("Enter Name: ");
    readLine(v.name, sizeof(v.name));

    printf("Enter Age: ");
    scanf("%d", &v.age);
    getchar();

    printf("Enter PANCARD: ");
    readLine(v.pancard, sizeof(v.pancard));

    printf("Enter ConstituencyID: ");
    scanf("%d", &v.constID);
    getchar();


    printf("Is Candidate (0/1): ");
    int temp;
    scanf("%d", &temp);
    getchar();
    if(temp<0 || temp>1){
        printf("Invalid Candidature By default set as Voter.\n");
        v.isCandidate = 0;
    }
    else
        v.isCandidate = temp;

    v.hasVoted = 0;

    addVoter(v);
    *out = v;
}

// voter list menu
void voterListMenu() {
    while (1) {
        printf("\n--- Voter List ---\n");
        printf("1. Add voter\n");
        printf("2. Update voter\n");
        printf("3. Delete voter\n");
        printf("4. Show voters\n");
        printf("5. Mark as candidate\n");
        printf("6. Remove candidate\n");
        printf("7. Back\n");
        printf("Choice: ");

        int ch;
        scanf("%d", &ch);
        getchar();

        switch (ch) {
            case 1: {
                Voter v;

                printf("Enter ID: ");
                scanf("%d", &v.voterID);
                getchar();

                printf("Enter Name: ");
                readLine(v.name, sizeof(v.name));

                printf("Enter Age: ");
                scanf("%d", &v.age);
                getchar();

                printf("Enter PANCARD: ");
                readLine(v.pancard, sizeof(v.pancard));

                printf("Enter Constituency: ");
                scanf("%d", &v.constID);

                printf("Is Candidate (0/1): ");
                int temp;
                scanf("%d", &temp);
                getchar();
                if(temp<0 || temp>1){
                    printf("Invalid Candidature By default set as Voter.\n");
                    v.isCandidate = 0;
                }
                else
                    v.isCandidate = temp;
                    
                v.hasVoted = 0;
                //printf("%d, %d\n", temp, v.isCandidate);
                addVoter(v);
                break;
            }

            case 2: {
                int id;
                printf("Enter ID: ");
                scanf("%d", &id);
                getchar();

                updateVoter(id);
                break;
            }

            case 3: {
                int id;
                printf("Enter ID: ");
                scanf("%d", &id);
                getchar();

                if (deleteVoter(id)) printf("Deleted.\n");
                else printf("Voter not found.\n");
                break;
            }

            case 4:
                showVoters();
                break;

            case 5: {
                int id;
                printf("Enter ID to mark as candidate: ");
                scanf("%d", &id);
                getchar();

                if (setCandidate(id, 1)) printf("Marked as candidate.\n");
                else printf("Candidate not found.\n");
                break;
            }

            case 6: {
                int id;
                printf("Enter ID to remove candidate: ");
                scanf("%d", &id);
                getchar();

                if (setCandidate(id, 0)) printf("Removed from candidates.\n");
                else printf("Candidate not found.\n");
                break;
            }

            case 7:
                return;

            default:
                printf("Invalid.\n");
                break;
        }
    }
}

// vote menu
void voteMenu() {
    while (1) {
        printf("\n--- Vote Count ---\n");
        printf("1. Show all vote counts\n");
        printf("2. Search candidate votes\n");
        printf("3. Back\n");
        printf("Choice: ");

        int ch;
        scanf("%d", &ch);
        getchar();

        switch (ch) {
            case 1:
                showAllVotes();
                break;

            case 2: {
                int id, votes;
                printf("Enter Candidate ID: ");
                scanf("%d", &id);
                getchar();

                if (getVoteCount(id, &votes)) 
                    printf("Candidate %d -> %d votes\n", id, votes);
                else 
                    printf("Candidate %d not found.\n", id);
                break;
            }

            case 3:
                return;

            default:
                printf("Invalid.\n");
                break;
        }
    }
}

// voter queue menu
void voterQueueMenu() {
    while (1) {
        printf("\n--- Voter Queue ---\n");
        printf("1. Login (Join Queue)\n");
        printf("2. Vote (Leave Queue)\n");
        printf("3. Show Queue\n");
        printf("4. Back\n");
        printf("Choice: ");

        int sub;
        scanf("%d", &sub);
        getchar();

        switch (sub) {
            case 1: {
                int id;
                Voter temp;
                Login l;

                printf("Enter ID: ");
                scanf("%d", &id);
                getchar();

                registerIfMissing(id, &temp);
                if (temp.voterID == -1) break;

                enqueueVoter(temp);

                l.voterID = temp.voterID;
                strcpy(l.name, temp.name);
                addLogin(l);
                break;
            }

            case 2:
                dequeueVoter();
                break;

            case 3:
                showQueue();
                break;

            case 4:
                return;

            default:
                printf("Invalid.\n");
                break;
        }
    }
}

// constituency menu
void constituencyMenu() {
    while (1) {
        printf("\n--- Constituency Tree ---\n");
        printf("1. Add constituency\n");
        printf("2. Show constituencies\n");
        printf("3. Back\n");
        printf("Choice: ");

        int ch;
        scanf("%d", &ch);
        getchar();

        switch (ch) {
            case 1: {
                int id;
                printf("Enter ConstituencyID: ");
                scanf("%d", &id);
                getchar();

                if(findConstNode(constRoot, id))
                    printf("Constituency: %d Already Exists.\n", id);
                else{
                    constRoot = insertConstNode(constRoot, id);
                    printf("Constituency: %d Added.\n", id);
                }
        }
            case 2:
                showConstAll();
                break;

            case 3:
                return;

            default:
                printf("Invalid.\n");
                break;
        }
    }
}
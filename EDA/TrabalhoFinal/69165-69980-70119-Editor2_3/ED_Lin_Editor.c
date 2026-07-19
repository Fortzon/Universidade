#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <ctype.h> // Necessário para tolower() e ispunct()
// https://www.w3resource.com/c-programming-exercises/hash/c-hash-exercises-10.php Inspiracao para a parte 2
// https://www.geeksforgeeks.org/c/rewind-in-c/ 

// defining a node
typedef struct Node //nó que guarda uma linha de 80 caracteres, aponta para o anterior e o proximo
{
    char data[81];
    struct Node* next;
    struct Node* prev;
} Node;

typedef struct HashNode//nó que vai ser usado para guardar uma palavra na hash table e apontar para o proximo
{
char word[100]; //Palavra
struct HashNode* next;//proximo nó(é zero ou se calharam na mesma casa é o que estava antes e este passa a ser o primeiro)
}HashNode;

HashNode** hashTable = NULL; //cria um "dicionario" para guardar as "páginas"(HashNodes) que por si cada uma têm uma palavra
int Hash_Size_Dinamic = 0; //variavel que é usada para mais tarde usarmos para por o tamanho dinamico calculado pela func

// Function to create a new node with given value as data
Node* createNode(char data[81]) //entra uma linha, sai um node
{
    Node* newNode = (Node*)malloc(sizeof(Node));
    if(newNode == NULL) {return NULL;}
    strncpy(newNode->data, data, 80);
    newNode->data[80] = '\0';
    newNode->next = NULL;
    newNode->prev = NULL;
    return newNode;
}

Node* helperInsertTextAfter(Node* targetNode, const char* text, int* nodesCreated)
{
    if (targetNode == NULL) return NULL;

    int totalLen = strlen(text);
    const char* currentPos = text;
    Node* lastInserted = targetNode;
    int count = 0;

    if (totalLen == 0)
    {
        Node* newNode = createNode("");
        if(newNode == NULL) {return lastInserted;}
        newNode->next = targetNode->next;
        newNode->prev = targetNode;
        if (targetNode->next != NULL) targetNode->next->prev = newNode;
        targetNode->next = newNode;
        if (nodesCreated){
            *nodesCreated = 1;
        }
        return newNode;
    }

    while (totalLen > 0)
    {
        char chunk[81];
        int chunkLen = (totalLen > 80) ? 80 : totalLen;

        strncpy(chunk, currentPos, chunkLen);
        chunk[chunkLen] = '\0';

        Node* newNode = createNode(chunk);
        if(newNode == NULL) { 
            if(nodesCreated){
                *nodesCreated = count;
            }
            return lastInserted;
        }
        newNode->next = lastInserted->next;
        newNode->prev = lastInserted;
        if(lastInserted->next != NULL) {
            lastInserted->next->prev = newNode;
        }
        lastInserted->next = newNode;

        lastInserted = newNode;
        currentPos += chunkLen;
        totalLen -= chunkLen;
        count++;
    }
    if(nodesCreated){
        *nodesCreated = count;
    }
    return lastInserted;
}

int getCurrentLineNumber(Node** head, Node* targetNode)
{
    if (targetNode == NULL || targetNode == *head)
    {
        return 0;
    }

    Node* temp = (*head)->next;
    int line = 1;
    while (temp != NULL){
        if (temp == targetNode){
            return line;
        }
        temp = temp->next;
        line++;
    }
    return 0;
}

typedef enum { undoInsert, undoDelete, undoEdit} OpType;

typedef struct UndoNode{
    OpType type;
    char text[1024];
    int position;
    int node_count;
    Node* saved_cursor;
    struct UndoNode* next;
} UndoNode;

UndoNode* undoStack = NULL;

void push_undo(OpType type, const char* text, int position, int node_count, Node* cursor) {
    UndoNode* new_op = (UndoNode*)malloc(sizeof(UndoNode));
    if (new_op == NULL) {
        return;
    }

    new_op->type = type;
    if (text != NULL) {
        strcpy(new_op->text, text);
    }
    else{
        new_op->text[0] = '\0';
    }
    new_op->position = position;
    new_op->node_count = node_count;
    new_op->saved_cursor = cursor;

    new_op->next = undoStack;
    undoStack = new_op;
}

UndoNode* pop_undo(){
    if (undoStack == NULL) {
        return NULL;
    }

    UndoNode* top = undoStack;
    undoStack = undoStack->next;
    return top;
}

// Function to insert a node at the beginning
void insertAtCursor(Node** head, Node** Cursor, const char* text)
{
    int posBefore = getCurrentLineNumber(head, *Cursor) + 1;
    int nodesCreated = 0;

    if (*Cursor == *head || *Cursor == NULL) {
        helperInsertTextAfter(*head, text, &nodesCreated);
        if((*head)->next != NULL){*Cursor = (*head)->next;}
    }
    else{
        Node* oldNext = (*Cursor)->next;
        helperInsertTextAfter(*Cursor, text, &nodesCreated);
        if((*Cursor)->next != oldNext){*Cursor = (*Cursor)->next;}
    }
    push_undo(undoInsert, NULL, posBefore, nodesCreated, *Cursor);
}

// Function to insert a node at a specified position
void insertAtPosition(Node** head, const char* text, int position)
{
    if (position < 1) {
        printf("Position should be >= 1.\n");
        return;
    }
    Node* temp = *head;
    for (int i=0; temp != NULL && i < position-1; i++)
    {
        temp = temp->next;
    }
    if (temp == NULL)
    {
        printf("Invalid character number.\n");
        return;
    }

    int nodesCreated = 0;
    helperInsertTextAfter(temp, text, &nodesCreated);
    push_undo(undoInsert, NULL, position, nodesCreated, NULL);
}

// Function to insert a node at the end
void insertAtEnd(Node** head, const char* text)
{
    Node* temp = *head;
    int position = 1;
    while(temp->next != NULL)
    {
        temp = temp->next;
        position++;
    }
    int nodesCreated = 0;
    helperInsertTextAfter(temp, text, &nodesCreated);
    push_undo(undoInsert, NULL, position, nodesCreated, NULL);
}

void deleteLine(Node** head, Node** Cursor)
{
 
    if (*Cursor == *head || *Cursor == NULL)
    {
        printf("You can't delete the head.\n"); //replicar      
        return;
    }

    Node* temp = *Cursor;

    int currentPos = getCurrentLineNumber(head, *Cursor);
    push_undo(undoDelete, (*Cursor)->data, currentPos, 1, NULL);

    if (temp->prev != *head)
    {
        *Cursor = temp->prev;
    }
    else{
        *Cursor = (temp->next != NULL) ? temp->next : *head;
    }

    if (temp->next != NULL){temp->next->prev = temp->prev;}
    if (temp->prev != NULL){temp->prev->next = temp->next;}

    free(temp);
}

// Function to delete a node from a specified position
void deleteCursor(Node** head, Node** Cursor, int position)
{
    if (position < 1)
    {
        printf("Position should be >= 1.\n");                                        //replicar      
        return;
    }

    Node* temp = (*head)->next;
    
    for (int i = 1; temp != NULL && i < position; i++) {
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Position is bigger than the node number or is the head.\n");
        return;
    }
    
    push_undo(undoDelete, temp->data, position, 1, *Cursor);

    if(temp == *Cursor)
    {
        deleteLine(head,Cursor);
    }
    else{
        if (temp->next != NULL) {temp->next->prev = temp->prev;}
        if (temp->prev != NULL) {temp->prev->next = temp->next;}
        
        free(temp);
    }
}

void EditAtCursor(Node** head, Node** Cursor, const char* text)
{
    if(*Cursor == *head || *Cursor == NULL)
    {
        printf("No active line to edit.\n");
        return;
    }
    int currentPos = getCurrentLineNumber(head, *Cursor);
    Node* prevNode = (*Cursor)->prev;
    Node* temp = *Cursor;
    
    if (temp->next != NULL) {temp->next->prev = temp->prev;}
    if (temp->prev != NULL) {temp->prev->next = temp->next;}

    push_undo(undoEdit, temp->data, currentPos, 1, NULL);
    free(temp);

    int nodesCreated = 0;
    Node* inserted = helperInsertTextAfter(prevNode, text, &nodesCreated);
    *Cursor = inserted;

    if (undoStack != NULL && undoStack->type == undoEdit)
    {
        undoStack->node_count = nodesCreated;
    }
}

// Function to insert a node at a specified position
void editAtPosition(Node** head, Node** Cursor, const char* text, int position)
{    
    if (position < 1) {
        printf("Position should be >= 1.\n");
        return;
    }

    Node* temp = (*head)->next;
    for (int i = 1; temp != NULL && i < position; i++) 
    {
        temp = temp->next;
    }
    if (temp == NULL) {
        printf("Position bigger than node number.\n");
        return;
    }

    if(temp == *Cursor)
    {
        EditAtCursor(head,Cursor,text);
    }
    else
    {
        Node* prevNode = temp->prev;

        if (temp->next != NULL) {temp->next->prev = temp->prev;}
        if (temp->prev != NULL) {temp->prev->next = temp->next;}
            
        push_undo(undoEdit, temp->data, position, 0, NULL);
        free(temp);

        if (prevNode != NULL) {
            int nodesCreated = 0;
            helperInsertTextAfter(prevNode, text, &nodesCreated);

            if(undoStack != NULL && undoStack->type == undoEdit)
            {
                undoStack->node_count = nodesCreated;
            }
        }
    }
}

void GoUp (Node* head, Node** Cursor) 
{
    if (*Cursor != NULL && (*Cursor)->prev != head && (*Cursor)->prev != NULL) 
    {
        *Cursor = (*Cursor)->prev;
    }
}

void GoDown (Node** Cursor) 
{
    if (*Cursor != NULL && (*Cursor)->next != NULL) 
    {
        *Cursor = (*Cursor)->next;
    }
}

// Function to print the list in forward direction
void printList(Node* head,Node* Cursor)
{
    Node* temp = head->next;
    int counter = 1;

    if(temp == NULL)
    {
        printf("Nothing to show.\n");
        return;
    }    

    while (temp != NULL) {
        if (temp == Cursor)
        {
            printf("%d> %s\n", counter, temp->data);
        }
        else
        {
        printf("%d: %s\n", counter, temp->data);
        }
        temp = temp->next;
        counter++;
    }
}

// Function to print the list in forward direction
void printCursor(Node* head,Node* Cursor)
{
    if(Cursor == head || Cursor == NULL)
    {
        printf("Cursor on the root.\n");
        return;
    }
    Node* temp = head->next;

    int counter = 1;
    while (temp != NULL && temp != Cursor)
    {
        temp = temp->next;
        counter++;
    }

    if (temp != NULL)
    {
        printf("%d> %s\n", counter, temp->data);
    }
}

void Search(Node* head, const char* target) 
{
    Node* temp = head->next; // Start after Sentinel
    int lineNum = 1;
    int found = 0;

    while (temp != NULL) 
    {
        if (strstr(temp->data, target) != NULL) 
        { // strstr ve quantas coisas e usamos para ver se existe no minimo uma cópia do que procuramos
            printf("%d: %s\n", lineNum, temp->data);
            found = 1;
        }
        temp = temp->next;
        lineNum++;
    }
    if (!found)
    {
        printf("Not found\n");
    }
}

void freeList(Node* head)
{
    Node* temp = head;
    while (temp != NULL)
    {
        Node* nextNode = temp->next;
        free(temp);
        temp = nextNode;
    }
}

void clearLine() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int word_to_hash_id(char* word)
{
    long hash = 5381; 
    int counter;
    while ((counter = (unsigned char)*word++)) //mete a posição do texto no counter e faz o text apontar para a proxima letra
    {
        hash = ((hash << 5) + hash) + tolower(counter);
    }

    int final_index = (int)(hash % Hash_Size_Dinamic);
    if(final_index < 0)
    {
        final_index = -final_index;
    }

    return final_index; //retorna para que sitio na hash table a palavra vai
}        

void insert_in_hash_table(char* word)
{
    int index=word_to_hash_id(word); //id da tabela para onde vamos por o texto
    HashNode* new_hash_node = (HashNode*)malloc(sizeof(HashNode));
    if (new_hash_node == NULL)
    {
        return; //erro ao criar novo nó para a tabela de hash
    }
    strncpy(new_hash_node->word,word, sizeof(new_hash_node->word) - 1);
    new_hash_node->word[sizeof(new_hash_node->word) - 1] = '\0';
    new_hash_node->next = hashTable[index]; //pomos o que já estava lá como o seguinte, o novo fica por cima (tipo stack)
    hashTable[index] = new_hash_node;
}

int search_hash_table(char* word) //1 se achou zero se n
{
    int index = word_to_hash_id(word);
    HashNode* temp = hashTable[index];
    while (temp != NULL)
    {
        if (strcasecmp(temp->word,word) == 0) //verifica se existe a palavra na hashtable
        {
            return 1;
        }
        temp = temp->next; //se n achar passa ao proximo até achar ou chegar a "zero"
    }
    return 0;
}

void remove_pontuation(char* word)
{
    int i = 0;
    int j = 0;

    while (word[i] != '\0'){
        if(!ispunct((unsigned char) word[i]) && !isspace((unsigned char) word[i])){
            word[j] = word[i];
            j++;
        }
        i++;
    }
    word[j] = '\0';
}


void spell(Node* head)
{
    Node* currently_checking = head->next; //comessa a verificar todo o texto dado.
    int line_counter = 1;

    while(currently_checking != NULL)
    {
        char copied_line[1024];
        strncpy(copied_line,currently_checking->data, sizeof(copied_line) - 1);
        copied_line[sizeof(copied_line) - 1] = '\0';

        char* end_of_line_indicators = strtok(copied_line," \t\n\r"); 
        while(end_of_line_indicators != NULL) 
        {
            char word_to_check[100];
            strncpy(word_to_check, end_of_line_indicators, sizeof(word_to_check) - 1);
            word_to_check[sizeof(word_to_check) - 1] = '\0';

            remove_pontuation(word_to_check);

            if (strlen(word_to_check) > 0)
            {
                if (search_hash_table(word_to_check) == 0)
                {
                    printf("Linha %d: %s \n",line_counter, word_to_check);
                }
            }
            end_of_line_indicators = strtok(NULL, " \t\n\r");
        }
        currently_checking = currently_checking->next;
        line_counter++;
    }
}

int open_dictionary()
{
    int line_counter = 0;
    int size_table = 0;
    int is_prime = 1;
    int found = 0;

    FILE* dictionary = fopen("portuguese.txt","r");;

    if (dictionary == NULL)
    {
        printf("Dictionary not found");
        return 0;
    }

    
    char Read_line[100]; 
    while (fgets(Read_line, sizeof(Read_line), dictionary)){
        Read_line[strcspn(Read_line, "\r\n")] = 0;
        if (strlen(Read_line) > 0)
        {   
            line_counter++;
        }
    }

    size_table = line_counter* 1.6;
    while (found == 0)
    {
        is_prime = 1;
        for (int i = 2; i* i <=size_table; i++)
        {
            if (size_table % i == 0)  
            {
                is_prime = 0;
                break;
            }
 
        }
        if (is_prime == 1)
        {
            found =1;
        }
        else
        {
            size_table++;
        }
    }
    
    Hash_Size_Dinamic = size_table;

    hashTable = (HashNode**)calloc(Hash_Size_Dinamic, sizeof(HashNode*));
    if(hashTable == NULL)
    {
        fclose(dictionary);
        return 0;
    }
    
    rewind(dictionary);

    while(fgets(Read_line, sizeof(Read_line), dictionary)){
        Read_line[strcspn(Read_line, "\r\n")] = 0;

        if(strlen(Read_line) > 0)
        {
            insert_in_hash_table(Read_line);
        }
    }

    fclose(dictionary);

    return 1;
}

void undo(Node** head, Node** Cursor)
{
    UndoNode* op = pop_undo();

    if (op == NULL)
    {
        printf("No actions to undo.\n");
        return;
    }

    Node* temp = *head;

    switch(op->type)
    {
        case undoDelete:
            for (int i = 0; temp != NULL && i < op->position - 1; i++)
            {
                temp = temp->next;
            }
            if(temp != NULL)
            {
                Node* restored = helperInsertTextAfter(temp, op->text, NULL);
                *Cursor = restored;
            }
            break;
        
        case undoInsert:
            for (int i = 0; temp != NULL && i < op->position; i++)
            {
                temp = temp->next;
            }
            for (int j = 0; j < op->node_count && temp != NULL && temp != *head; j++)
            {         
                Node* toDelete = temp;
                temp = temp->next;

                if(*Cursor == toDelete) {
                    if(toDelete->prev != *head){
                        *Cursor = toDelete->prev;
                    }
                    else{
                        *Cursor = (toDelete->next != NULL && toDelete->next != temp) ? toDelete->next : *head;
                    }
                }
                
                if(toDelete->next != NULL){
                    toDelete->next->prev = toDelete->prev;
                }

                if(toDelete->prev != NULL){
                    toDelete->prev->next = toDelete->next;
                }
                free(toDelete);
            }

            if(*Cursor == NULL || (*Cursor != *head && getCurrentLineNumber(head, *Cursor) == 0)) {
                *Cursor = ((*head)->next != NULL) ? (*head)->next : *head;
            }
            break;

        case undoEdit:
            for (int i = 0; temp != NULL && i < op->position; i++)
            {
                temp = temp->next;
            }
            
            Node* prevAnchor = NULL;
            if(temp != NULL)
            {
                prevAnchor = temp->prev;
            }

            for(int i = 0; i < op->node_count && temp != NULL && temp != *head; i++){
                Node* toDelete = temp;
                temp = temp->next;

                if(toDelete->next != NULL){
                    toDelete->next->prev = toDelete->prev;
                }

                if(toDelete->prev != NULL){
                    toDelete->prev->next = toDelete->next;
                }

                if(*Cursor == toDelete) {
                    *Cursor = (toDelete->prev != *head) ? toDelete->prev : ((temp != NULL) ? temp : *head);
                }
                free(toDelete);
            }

            if(prevAnchor != NULL) {
                Node* restored = helperInsertTextAfter(prevAnchor, op->text, NULL);
                *Cursor = restored;
            }
            break;

        default:
            printf("Operation not recognized.\n");
            break;
    }

    if(op->saved_cursor != NULL){
        Node* check = (*head)->next;
        int cursorValid = 0;
        while (check != NULL)
        {
            if(check == op->saved_cursor){
                cursorValid = 1;
                break;
            }
            check = check->next;
        }
        if(cursorValid || op->saved_cursor == *head){
            *Cursor = op->saved_cursor;
        }
    }

    free(op);
}


int main() {
    Node* head = createNode("");

    if(head == NULL){return 1;}
    open_dictionary();

    Node* Cursor = head;

    char command[50];
    char buffer[1024];

    printf("ED-Lin Editor Started. Introduce the commands:\n");

    while(scanf("%49s", command) != EOF){
        if(strcmp(command, "InsertInCursor") == 0)
        {
            if(scanf(" \"%1023[^\"]\"", buffer) == 1)
            {
                insertAtCursor(&head, &Cursor, buffer);
            }
            else{
                clearLine();
            }
        }
        else if(strcmp(command, "InsertInLine") == 0)
        {
            int pos;
            if(scanf("%d \"%1023[^\"]\"", &pos, buffer) == 2)
            {
                insertAtPosition(&head, buffer, pos);
                if (Cursor == head && head->next != NULL) {Cursor = head->next;}
            }
            else{
                clearLine();
            }
        }
        else if(strcmp(command, "InsertEnd") == 0)
        {
            if(scanf(" \"%1023[^\"]\"", buffer) == 1)
            {
                insertAtEnd(&head, buffer);
                if (Cursor == head && head->next != NULL) {Cursor = head->next;}
            }
            else{
                clearLine();
            }
        }
        else if(strcmp(command, "DeleteLine") == 0)
        {
            deleteLine(&head, &Cursor);
        }
        else if(strcmp(command, "DeleteCursor") == 0)
        {
            int pos;
            if(scanf("%d", &pos) == 1)
            {
                deleteCursor(&head, &Cursor, pos);
            }
            else{
                clearLine();
            }
        }
        else if(strcmp(command, "EditCursor") == 0)
        {
            if(scanf(" \"%1023[^\"]\"", buffer) == 1)
            {
                EditAtCursor(&head, &Cursor, buffer);
            }
            else{
                clearLine();
            }
        }
        else if(strcmp(command, "EditLine") == 0)
        {
            int pos;
            if(scanf("%d \"%1023[^\"]\"", &pos, buffer) == 2)
            {
                editAtPosition(&head, &Cursor, buffer, pos);
            }
            else{
                clearLine();
            }
        }
        else if(strcmp(command, "GoUp") == 0)
        {
            GoUp(head, &Cursor);
        }
        else if(strcmp(command, "GoDown") == 0)
        {
            GoDown(&Cursor);
        }
        else if(strcmp(command, "Print") == 0)
        {
            printList(head, Cursor);
        }
        else if(strcmp(command, "PrintCursor") == 0)
        {
            printCursor(head, Cursor);
        }
        else if(strcmp(command, "Search") == 0)
        {
            if(scanf(" \"%1023[^\"]\"", buffer) == 1)
            {
                Search(head, buffer);
            }
            else{
                clearLine();
            }
        }
        else if(strcmp(command, "Spell") == 0)
        {
            spell(head);
        }
        else if(strcmp(command, "Undo") == 0)
        {
            undo(&head, &Cursor);
        }
        else if(strcmp(command, "Exit") == 0)
        {
            break;
        }
        else{
            printf("Invalid command\n");
            clearLine();
        }
        
    }
    freeList(head);

    UndoNode* currentUndo = undoStack;
    while (currentUndo != NULL) {
        UndoNode* nextUndo = currentUndo->next;
        free(currentUndo);
        currentUndo = nextUndo;
    }

    if(hashTable != NULL) {
        for (int i = 0; i < Hash_Size_Dinamic; i++)
        {
            HashNode* currentHash = hashTable[i];
            while(currentHash != NULL){
                HashNode* nextHash = currentHash->next;
                free(currentHash);
                currentHash = nextHash;
            }
        }
        free(hashTable);
    }

    return 0;
}
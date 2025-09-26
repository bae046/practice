#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <assert.h>
#include <stdbool.h>
#include <string.h>


void trim(char* _buf) 
{
    int src = 0, dst = 0;
    while (_buf[src])
    {
        if (!isspace((unsigned char)_buf[src]))
            _buf[dst++] = _buf[src];
        src++;
    }
    _buf[dst] = '\0';
}

typedef struct _tagStack 
{
    char cArr[1000];
    int  iCount;
} tStack;

void stack_push(tStack* _stack, char _cData)
{
    _stack->cArr[_stack->iCount] = _cData;
    ++_stack->iCount;
}

void stack_pop(tStack* _stack)
{
    if (0 == _stack->iCount)
    {
        assert(NULL);
    }
    else
    {
        --_stack->iCount;
    }
}

char stack_top(tStack* _stack)
{
    if (0 == _stack->iCount)
    {
        return '\0';
    }
    else 
    {
        return _stack->cArr[_stack->iCount - 1];
    }
}

bool stack_empty(tStack* _stack)
{
    if (0 == _stack->iCount)
    {
        return true;
    }
    else
    {
        return false;
    }
}

typedef struct _tagNode 
{
    char             cData;
    struct _tagNode* pLeftChild;
    struct _tagNode* pRightChild;
} tNode;

tNode* create_node(char _cData) {
    tNode* newNode = (tNode*)malloc(sizeof(tNode));
    newNode->cData = _cData;
    newNode->pLeftChild = NULL;
    newNode->pRightChild = NULL;
    return newNode;
}

tNode* build_tree(char* _buf)
{   
    tNode* pRootNode = NULL;
    tStack stack = { 0 };
    tNode* cFind[1000] = { 0 };
    
    for (size_t i = 0; i < strlen(_buf); ++i)
    {   
        
        if ('(' == _buf[i]) 
        {
            stack_push(&stack, _buf[i]);
        }
        else if (isalpha(_buf[i]))
        {   
            tNode* newNode = create_node(_buf[i]);
            if (NULL == pRootNode) 
            {
                pRootNode = newNode;
            }
            stack_push(&stack, _buf[i]);
            cFind[_buf[i]] = newNode;
        }
        else if (')' == _buf[i])
        {   
            tNode* pOlder = NULL;
            tNode* pYounger = NULL;

            while (true)
            {   
                if ('(' == stack_top(&stack))
                {
                    stack_pop(&stack); // ( 제거
                    break;
                }
                else
                {   
                    if (NULL == pOlder)
                    {
                        pOlder = cFind[stack_top(&stack)];
                    }
                    else 
                    {
                        pYounger = cFind[stack_top(&stack)];
                    } 
                    stack_pop(&stack);
                }
            } 
            
            tNode* pParent = cFind[stack_top(&stack)];
            
            if (pParent)
            {
                if (!pYounger)
                {
                    pParent->pLeftChild = pOlder;
                }
                else 
                {
                    pParent->pLeftChild = pYounger;
                    pParent->pRightChild = pOlder;
                }
                
            }
            
            if (pRootNode == pParent) // 부모노드가 루트 노드라면 탈출
            {
                return pRootNode;
            }
        }  
    }
    
}
void release_tree(tNode* _culNode) 
{
    if (!_culNode)
    {
        return;
    }
    else 
    {
        release_tree(_culNode->pLeftChild);
        release_tree(_culNode->pRightChild);
        free(_culNode);
    }
   
}

void pre_order(tNode* pNode) 
{   
    tStack stack = { 0 };
    tNode* cFind[1000] = { 0 };
    
    tNode* culNode = pNode;

    while (NULL == culNode) 
    {
        printf("%c ", culNode->cData);
        if (NULL != culNode->pRightChild) 
        {
            stack_push(&stack, culNode->pRightChild->cData);
            cFind[culNode->pRightChild->cData] = culNode->pRightChild;
        }
        culNode = culNode->pLeftChild;
    }
    
    while



}

int main()
{
    char buf[1000];

    scanf("%999[^\n]", buf);

    trim(buf); 
    
    tNode* root = build_tree(buf);
    
    pre_order(root);

   
    
    
    
    
    
    release_tree(root);
    
    return 0;
}

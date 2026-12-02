/*
 * @author: YuZhangWang
 * @date: 2022-06-18 15:34:46
 * @link: https://yuzhang.wang/
 */

#include <stdio.h>
#include <malloc.h>
#include <stdlib.h>

// 用双结构体存储数据
typedef struct Node
{
    int Data;
    struct Node* Next;
} Node, *Pnode;
typedef struct Stack
{
    Pnode Top;
    Pnode Base;

} Stack, *StackPointer;

void Init(StackPointer);             // 初始化函数
void Push(StackPointer S, int Val);  // 入栈操作
void PrintS(StackPointer S);         // 打印栈
int Pop(StackPointer S, int* P);     // 出栈操作
int Empty(StackPointer S);           // 判空
void Clear(StackPointer S);          // 清空
int GetLength(StackPointer S);       // 取得栈的长度

int main()
{
    Stack S;
    Init(&S);
    char Ch[100], *P;
    int E;
    P = Ch;
    printf("输入一个含有()[]{}的括号表达式:\n");
    if (fgets(Ch, sizeof(Ch), stdin) == NULL)
    {
        printf("读取输入失败\n");
        return 1;
    }
    while (*P)
    {
        switch (*P)
        {
        case '{':
        case '[':
        case '(':
            Push(&S, *P++);  // 左括号就入栈
            break;
        case '}':
        case ']':
        case ')':
            Pop(&S, &E);  // 右括号出栈
            if ((E == '{' && *P == '}') || (E == '[' && *P == ']') || (E == '(' && *P == ')'))
            {
                P++;
            }
            else
            {
                printf("括号不匹配！\n");
                exit(-1);
            }
            break;
        default:  // 其他字符就后移
            P++;
        }
    }

    if (Empty(&S))
    {
        printf("括号匹配成功");
    }
    else
    {
        printf("缺少右括号");
    }
    return 0;
}

void Init(StackPointer S)
{
    S->Top = (Pnode)malloc(sizeof(Node));
    if (S->Top == NULL)
    {
        printf("动态内存分配失败\n");
        exit(-1);
    }
    else
    {
        S->Base = S->Top;
        S->Top->Next = NULL;
    }
}

int GetLength(StackPointer S)
{
    Pnode P = S->Top;
    int Count = 0;
    while (P != S->Base)
    {
        Count++;
        P = P->Next;
    }
    return Count;
}

void Push(StackPointer S, int Val)
{
    Pnode New = (Pnode)malloc(sizeof(Node));
    New->Data = Val;
    New->Next = S->Top;
    S->Top = New;
}

void PrintS(StackPointer S)
{
    Pnode P = S->Top;
    if (P == NULL)
    {
        printf("错误\n");
        exit(-1);
    }
    while (P->Next != NULL)
    {
        printf("%d", P->Data);
        P = P->Next;
    }
    printf("\n");
}

int Empty(StackPointer S)
{
    if (S->Top == S->Base)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

int Pop(StackPointer S, int* Val)
{
    if (Empty(S))
    {
        return 0;
    }
    else
    {
        Pnode Q = S->Top;
        *Val = Q->Data;
        S->Top = Q->Next;
        free(Q);
        return 1;
    }
}

void Clear(StackPointer S)
{
    if (Empty(S))
    {
        return;
    }
    else
    {
        Pnode P = S->Top;
        Pnode Q = NULL;
        while (P != S->Base)
        {
            Q = P->Next;
            free(P);
            P = Q;
        }
        S->Top = S->Base;
    }
}

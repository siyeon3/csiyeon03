//////////////////////////////////////////////////////////////////////////////////

/* CE1007/CZ1007 자료구조
실습 시험: 섹션 A - 연결 리스트 문제
목적: 문제 6에 필요한 함수 구현 */

//////////////////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <stdlib.h>

//////////////////////////////////////////////////////////////////////////////////

typedef struct _listnode
{
	int item;
	struct _listnode *next;
} ListNode; // ListNode 구조체 정의 (변경 금지)

typedef struct _linkedlist
{
	int size;
	ListNode *head;
} LinkedList; // LinkedList 구조체 정의 (변경 금지)

//////////////////////// 함수 원형 선언 /////////////////////////////////////

// moveMaxToFront 함수의 원형 (변경 금지)
int moveMaxToFront(ListNode **ptrHead);

void printList(LinkedList *ll);
void removeAllItems(LinkedList *ll);
ListNode *findNode(LinkedList *ll, int index);
int insertNode(LinkedList *ll, int index, int value);
int removeNode(LinkedList *ll, int index);

//////////////////////////// main() //////////////////////////////////////////////

int main()
{
	int c, i, j;
	c = 1;

	LinkedList ll;
	// 연결 리스트 초기화 (빈 리스트로 시작)
	ll.head = NULL;
	ll.size = 0;

	printf("1: 연결 리스트에 정수 삽입:\n");
	printf("2: 저장된 값 중 가장 큰 값을 리스트의 맨 앞으로 이동:\n");
	printf("0: 종료:\n");

	while (c != 0)
	{
		printf("메뉴 선택(1/2/0): ");
		scanf("%d", &c);

		switch (c)
		{
		case 1:
			printf("연결 리스트에 추가할 정수를 입력하세요: ");
			scanf("%d", &i);
			j = insertNode(&ll, ll.size, i);
			printf("현재 연결 리스트: ");
			printList(&ll);
			break;
		case 2:
			moveMaxToFront(&(ll.head)); // 이 함수를 구현해야 함
			printf("가장 큰 값을 앞으로 옮긴 뒤의 연결 리스트: ");
			printList(&ll);
			removeAllItems(&ll);
			break;
		case 0:
			removeAllItems(&ll);
			break;
		default:
			printf("잘못된 선택입니다.\n");
			break;
		}
	}
	return 0;
}

////////////////////////////////////////////////////////////////////////

int moveMaxToFront(ListNode **ptrHead)
{
	// 예외: 헤드 포인터 자체가 없거나, 리스트가 비었으면 실패
	if (ptrHead == NULL || *ptrHead == NULL)
		return -1;

	ListNode *head = *ptrHead;

	// 노드가 하나뿐이면 이미 맨 앞이므로 할 일 없음
	if (head->next == NULL)
		return 0;

	// 순회용 포인터들
	ListNode *prev = NULL; // 현재 노드(cur)의 이전 노드
	ListNode *cur = head;  // 현재 노드

	// 최댓값 노드와 그 이전 노드 추적
	ListNode *maxNode = head; // 지금까지 본 최댓값 노드
	ListNode *prevMax = NULL; // 최댓값 노드의 이전 노드 (maxNode가 head면 NULL)

	// 한 번 순회하며 최댓값 노드를 찾는다
	while (cur != NULL)
	{
		if (cur->item > maxNode->item)
		{
			maxNode = cur;
			prevMax = prev;
		}
		prev = cur;
		cur = cur->next;
	}

	// 최댓값이 이미 맨 앞(head)라면 이동 불필요
	if (prevMax == NULL)
		return 0;

	// 1) 최댓값 노드를 원래 자리에서 떼고
	prevMax->next = maxNode->next;

	// 2) 최댓값 노드를 기존 head 앞에 붙인 뒤
	maxNode->next = *ptrHead;

	// 3) head를 최댓값 노드로 바꾼다
	*ptrHead = maxNode;

	return 0;
}

//////////////////////////////////////////////////////////////////////////////////

void printList(LinkedList *ll)
{

	ListNode *cur;
	if (ll == NULL)
		return;
	cur = ll->head;

	if (cur == NULL)
		printf("Empty");
	while (cur != NULL)
	{
		printf("%d ", cur->item);
		cur = cur->next;
	}
	printf("\n");
}

ListNode *findNode(LinkedList *ll, int index)
{

	ListNode *temp;

	if (ll == NULL || index < 0 || index >= ll->size)
		return NULL;

	temp = ll->head;

	if (temp == NULL || index < 0)
		return NULL;

	while (index > 0)
	{
		temp = temp->next;
		if (temp == NULL)
			return NULL;
		index--;
	}

	return temp;
}

int insertNode(LinkedList *ll, int index, int value)
{

	ListNode *pre, *cur;

	if (ll == NULL || index < 0 || index > ll->size + 1)
		return -1;

	// 리스트가 비었거나 첫 번째 노드에 삽입할 경우, head 포인터를 업데이트
	if (ll->head == NULL || index == 0)
	{
		cur = ll->head;
		ll->head = malloc(sizeof(ListNode));
		ll->head->item = value;
		ll->head->next = cur;
		ll->size++;
		return 0;
	}

	// 삽입할 위치의 이전 노드와 현재 노드를 찾음
	// 새 노드를 생성하고 링크를 재연결
	if ((pre = findNode(ll, index - 1)) != NULL)
	{
		cur = pre->next;
		pre->next = malloc(sizeof(ListNode));
		pre->next->item = value;
		pre->next->next = cur;
		ll->size++;
		return 0;
	}

	return -1;
}

int removeNode(LinkedList *ll, int index)
{

	ListNode *pre, *cur;

	// 삭제 가능한 최대 인덱스는 size-1
	if (ll == NULL || index < 0 || index >= ll->size)
		return -1;

	// 첫 번째 노드를 삭제하는 경우, head 포인터를 업데이트
	if (index == 0)
	{
		cur = ll->head->next;
		free(ll->head);
		ll->head = cur;
		ll->size--;

		return 0;
	}

	// 삭제할 위치의 이전 노드와 다음 노드를 찾음
	// 대상 노드를 free하고 링크를 재연결
	if ((pre = findNode(ll, index - 1)) != NULL)
	{

		if (pre->next == NULL)
			return -1;

		cur = pre->next;
		pre->next = cur->next;
		free(cur);
		ll->size--;
		return 0;
	}

	return -1;
}

void removeAllItems(LinkedList *ll)
{
	ListNode *cur = ll->head;
	ListNode *tmp;

	while (cur != NULL)
	{
		tmp = cur->next;
		free(cur);
		cur = tmp;
	}
	ll->head = NULL;
	ll->size = 0;
}

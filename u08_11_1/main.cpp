#include <iostream>

void setPotion(int count, int* p_HPPotion, int* p_MPPotion);
void printHPorMP(bool isMp, int* status);
void consume_potion(bool isMpPotion, int* potion, int* status);
void status_Up(bool isMp, int* status);
void use_skill(int* mp);
void special_move(int* mp);

int main() {
	int status[4];		// HP, MP, 공격력, 방어력을 저장할 배열
	int choice;			// 입력값을 받을 변수
	int p_HPPotion, p_MPPotion;	// 포션수를 저장할 변수
	do {	// HP, MP 입력
		std::cout << "HP와 MP를 입력해주세요: << ";
		std::cin >> status[0] >> status[1];
	} while (status[0] <= 50 || status[1] <= 50);

	do { // 공격력, 방어력 입력
		std::cout << "공격력과 방어력을 입력해주세요: << ";
		std::cin >> status[2] >> status[3];
	} while (status[2] <= 0 || status[3] <= 0);

	setPotion(5, &p_HPPotion, &p_MPPotion);	// 물약수 5개 지정
	std::cout << "=============================================" << std::endl;
	std::cout << "스탯 관리 시스템>\n\
		1. HP 회복\n\
		2. MP 회복\n\
		3. HP 강화\n\
		4. MP 강화\n\
		5. 공격 스킬 사용\n\
		6. 필살기 사용\n\
		7. 나가기" << std::endl;
	do {	// 스위치문을 이용한 선택 분기
		std::cout << "번호를 선택해주세요 : ";
		std::cin >> choice;
		switch (choice)
		{
		case 1:
			consume_potion(false, &p_HPPotion, status);
			break;
		case 2:
			consume_potion(true, &p_MPPotion, status);
			break;
		case 3:
		case 4:
			status_Up(choice - 3, status);
			break;
		case 5:
			use_skill(&status[1]);
			break;
		case 6:
			special_move(&status[1]);
		case 7:
			std::cout << "프로그램을 종료합니다." << std::endl;
		}
	} while (choice != 7);	// 종료값이 입력되지 않는한 무한반복
	return 0;
}

void setPotion(int count, int* p_HPPotion, int* p_MPPotion)	// 포션 개수 지정
{
	std::cout << "* 포션이 지급되었습니다. (HP, MP 포션 각 " << count << "개)" << std::endl;
	*p_HPPotion = count;
	*p_MPPotion = count;
}

void printHPorMP(bool isMp, int* status) // 현재 HP or MP 출력
{ 
	if (isMp)
		std::cout << "현재 MP: " << status[1] << std::endl;
	else
		std::cout << "현재 HP: " << status[0] << std::endl;
}

void consume_potion(bool isMpPotion, int* potion, int* status) // HP or MP 물약 소모
{
	if (*potion > 0) {
		status[isMpPotion] += 20;
		(*potion)--;
		if (isMpPotion)
			std::cout << "MP";
		else
			std::cout << "HP";
		std::cout << "가 20 회복되었습니다. 포션이 1개 차감됩니다." << std::endl;
		printHPorMP(isMpPotion, status);
		std::cout << "남은 포션 수: " << *potion << std::endl;
	}
	else
		std::cout << "포션이 부족합니다." << std::endl;

}

void status_Up(bool isMp, int* status)  // HP or MP 2배 증가
{ 
	if (isMp)
		std::cout << "* MP";
	else
		std::cout << "* HP";
	status[isMp] *= 2;

	std::cout << "가 2배로 증가되었습니다." << std::endl;
	printHPorMP(isMp, status);
}

void use_skill(int* mp) // mp를 소모하는 스킬
{
	if (*mp >= 50)
	{
		*mp -= 50;
		std::cout << "* 스킬을 사용하여 MP가 50 소모되었습니다." << std::endl;
		std::cout << "현재 MP: " << *mp << std::endl;
	}
	else
		std::cout << "스킬 사용이 불가합니다." << std::endl;
}

void special_move(int* mp) // mp를 소모하는 필살기
{
	*mp /= 2;
	std::cout << "* 스킬을 사용하여 MP가 50% 소모되었습니다." << std::endl;
	std::cout << "현재 MP: " << std::endl;
}
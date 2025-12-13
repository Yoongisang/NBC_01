#include <iostream>

using namespace std;

#pragma region 함수 모음
void setPotion(int count, int* p_HPPotion, int* p_MPPotion)
{
	// 포션 지급
	*p_HPPotion = count;
	*p_MPPotion = count;
}

void supplyPotion(int* p_HPPotion, int* p_MPPotion)
{
	//포션 하나씩 추가
	*p_HPPotion += 1;
	*p_MPPotion += 1;
}
#pragma endregion 

int main()
{
#pragma region 변수 선언
	// 0 == HP, 1 == MP, 2 == 공격력, 3 == 방어력, 4 == 힘 들을 0 으로 초기화
	int status[5] = {};
	// 레벨 과 레벨업 포인트
	int Lv = 1;
	int LvPoint = 0;
	// HP포션 MP포션
	int HPPotion = 0;
	int MPPotion = 0;
	// HP MP 값 충족 체크(둘다 50 초과)
	bool HPMPPassed = false;
	// 공격력 방어력 값 충족 체크(둘다 0 초과)
	bool AtkDefPassed = false;
	// 힘 입력 값 충족 체크
	bool str = false;
	// HP포션 MP 포션 최초 지급 체크
	bool Potion = false;
#pragma endregion
	// 게임 루프 진입
	while (true)
	{

#pragma region 초기입력
		// HPMP 입력
		if (HPMPPassed == false)
		{
			cout << "HP와 MP를 입력해 주세요: ";
			cin >> status[0] >> status[1];

			if (status[0] > 50 && status[1] > 50)
			{
				HPMPPassed = true;
			}
			else
			{
				cout << "HP나 MP의 값이 너무 작습니다. 다시 입력해주세요." << '\n';
			}
			continue;
		}

		// 공격력 방어력 입력
		if (AtkDefPassed == false)
		{


			cout << "공격력과 방어력을 입력해주세요: ";
			cin >> status[2] >> status[3];

			if (status[2] > 0 && status[3] > 0)
			{
				AtkDefPassed = true;
			}
			else
			{
				cout << "공격력과 방어력 값이 너무 작습니다. 다시 입력해주세요." << '\n';
			}
			continue;
		}

		// 힘 입력
		if (str == false)
		{


			cout << "str: ";
			cin >> status[4];

			if (status[4] > 0)
			{
				str = true;
			}
			else
			{
				cout << "힘 값이 너무 작습니다. 다시 입력해주세요." << '\n';
			}
			continue;
		}

		// 포션 지급(5개씩)
		if (Potion == false)
		{
			// 포션 지급 함수 호출
			setPotion(5, &HPPotion, &MPPotion);
			// 포션 지급 완료
			Potion = true;

			cout << "* 포션이 지급되었습니다. (HP, MP 포션 각 5개)" << '\n';
		}
#pragma endregion

#pragma region 시스템 화면
		// 시스템 화면
		cout << "=============================================" << '\n';
		cout << "<스탯 관리 시스템>" << '\n';
		cout << "1. HP UP" << '\n';
		cout << "2. MP UP" << '\n';
		cout << "3. 공격력 UP" << '\n';
		cout << "4. 방어력 UP" << '\n';
		cout << "5. 현재 능력치" << '\n';
		cout << "6. Level UP" << '\n';
		cout << "7. STR UP" << '\n';
		cout << "0. 나가기" << '\n';
#pragma endregion	

#pragma region 입력 로직 

		// 시스템 입력 정수 한번만 선언 되면 되기 때문에 while문의 밖에
		int cmd;

		while (true)
		{
			cout << "번호를 선택해주세요: ";
			cin >> cmd;
			// 선택지에 번호 마다 기능 구현 0 ~ 7 이외는 다시 입력하도록
			switch (cmd)
			{
			case 1:
				// HP 포션 사용
				if (HPPotion > 0)
				{
					status[0] += 20;
					HPPotion--;
					cout << "* HP가 20 증가되었습니다. 포션이 1개 차감됩니다." << '\n';
					cout << "현재 HP: " << status[0] << '\n';
					cout << "남은 포션 수: " << HPPotion << '\n';
				}
				else
				{
					cout << "포션이 부족합니다." << '\n';
				}
				break;
			case 2:
				// MP 포션 사용
				if (HPPotion > 0)
				{
					status[1] += 20;
					MPPotion--;
					cout << "* MP가 20 증가되었습니다. 포션이 1개 차감됩니다." << '\n';
					cout << "현재 MP: " << status[1] << '\n';
					cout << "남은 포션 수: " << MPPotion << '\n';
				}
				else
				{
					cout << "포션이 부족합니다." << '\n';
				}
				break;
			case 3:
				// 공격력 2배 증가
				status[2] *= 2;
				cout << "* 공격력이 2배로 증가되었습니다." << '\n';
				cout << "현재 공격력: " << status[2] << '\n';

				break;
			case 4:
				// 방어력 2배 증가
				status[3] *= 2;
				cout << "* 방어력이 2배로 증가되었습니다." << '\n';
				cout << "현재 방어력: " << status[3] << '\n';
				break;
			case 5:
				// 현재 능력치
				cout << "현재 Lv : " << Lv << ", " << "HP : " << status[0] << ", " << "MP : " << status[1] << ", ";
				cout << "공격력 : " << status[2] << ", " << "방어력 : " << status[3] << ", " << "STR : " << status[4] <<'\n';
				cout << "남은 HP/MP 포션 수 : " << HPPotion << "/" << MPPotion << '\n';
				break;
			case 6:
				//레벨업 및 포션 추가
				Lv++;
				supplyPotion(&HPPotion, &MPPotion);
				cout << "* 레벨업! HP/MP 포션이 지급됩니다." << '\n';
				cout << "남은 HP/MP 포션 수 : " << HPPotion << "/" << MPPotion << '\n';
				break;
			case 7:
				// 힘 증가
				status[4] += 10;
				cout << "* STR이 10 증가되었습니다." << '\n';
				cout << "현재 STR: " << status[4] << '\n';
				break;
			case 0:
				cout << "프로그램을 종료합니다." << '\n';
				return 0;
			default:
				cout << "잘못된 입력입니다." << '\n';
				break;
			}
		}
		
	}
#pragma endregion

	return 0;
}
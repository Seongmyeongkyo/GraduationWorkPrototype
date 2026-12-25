# Round 01 · Landscape6

플레이 영역 72×72m. 기존 Round01 WarmForest 배치 도면을 기반으로 새 Landscape를 제작했습니다. `Terrain/`에는 편집용 253×253 높이맵, 지면 페인트 레이어의 초기 가중치, 배치 원본이 있습니다.

## Fab 무료 환경 에셋

| 에셋 | 제작자 | 라이선스 | 사용 내용 |
| --- | --- | --- | --- |
| [Mobile Trees Model](https://www.fab.com/listings/87f57389-c909-415d-8533-863c221a1530) | Tree Master | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) | 크기·비율 조정, 나무껍질과 양면 잎 재질, LOD 설정 |
| [Mossy Tree](https://www.fab.com/listings/a0036f6b-139f-4d75-adb1-c814d28d4c5e) | Ryoto Rio | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) | 지면 메시 제거, 크기와 피벗 조정 |
| [Mossy Forest Boulder](https://www.fab.com/listings/8cf6b5fa-fc74-4e00-aa37-8cb239bf9782) | Quixel Megascans | [Fab Standard License](https://www.fab.com/eula) | Low 모델, 크기·피벗 조정 및 PBR 머터리얼 |
| [Forest European Broadleaf Ground Rock M 01](https://www.fab.com/listings/52b8ee4b-92d7-463f-b520-93d2877a257f) | Quixel Megascans | Fab Standard License | Low 모델, 크기·피벗 조정 및 PBR 머터리얼 |
| [Beech Fern](https://www.fab.com/listings/00b15724-f11f-448d-8710-3167dab82cda) | Quixel Megascans | Fab Standard License | Low 품질의 Var A/D LOD1, PBR 및 잎 마스크 |
| [Forest Floor](https://www.fab.com/listings/66ea2075-8a3d-46a5-9807-a721c4b04446) | Quixel Megascans | Fab Standard License | 1K Base Color / Normal / Roughness, Landscape 페인트 재질 |
| [Dry Soil Surface](https://www.fab.com/listings/b1738895-d937-4bdf-9284-7fbfb2c41879) | Quixel Megascans | Fab Standard License | 1K Base Color / Normal / Roughness, Landscape 흙 재질 |
| [Blackberry](https://www.fab.com/listings/5839c15b-97f3-452f-9ddd-3318ea2d44b4) | Quixel Megascans | Fab Standard License | Var C/E/F/G LOD2, 둔덕의 관목과 부쉬 내부 |
| [Wild Grass](https://www.fab.com/listings/50d9a417-73ed-4132-9421-6be3d4f7432e) | Quixel Megascans | Fab Standard License | Var A/D/E LOD1, 기습용 부쉬와 길가의 낮은 풀 |
| [Dry Fallen Leaves](https://www.fab.com/listings/cf0e09ac-8e22-42d9-89d2-a991b8cadc0f) | Quixel Megascans | Fab Standard License | 1K 스캔 재질, Landscape와 별도 제작한 낙엽 메시 |
| [Forest Moss](https://www.fab.com/listings/bc992592-b1b3-4dca-b9c8-d19ce35338b8) | Quixel Megascans | Fab Standard License | 1K 스캔 재질, 둔덕의 이끼 |

`Terrain/T_WoodlandCover.png`의 R 채널은 길 가장자리의 식생 분포, G 채널은 나무와 바위 주변의 명암, B 채널은 흙의 색 변화에 사용합니다.

`Terrain/T_BankDetail.png`에는 이끼(R), 낙엽(G), 식생 아래 명암(B)을 담았습니다. `Terrain/Understory.json`에는 부쉬의 판정 위치와 크기, 하층 식생의 배치를 저장했습니다. 부쉬 판정은 레벨의 `Gameplay/Ambush` 폴더에서 조정합니다.

신규 Unreal 콘텐츠는 `/Game/Environment/Round01_Landscape6`에 있습니다. 레벨은 `/Game/Map/L_Round01_WarmForest_Landscape6`입니다.

밝은 버전인 `L_Round01_WarmForest_Landscape6_Bright`의 은신 부쉬 12곳에는 직접 제작한 긴잎 풀 두 종류를 사용합니다. 원본은 `Ambush/SM_AmbushSedge_A.fbx`와 `Ambush/SM_AmbushSedge_D.fbx`입니다. 잎의 밑동·중간·끝 색상은 `Bright/Ambush/MI_AmbushSedge_Forest`의 `RootTint`, `BladeTint`, `TipTint`에서 각각 조절합니다. 길가의 낮은 풀에는 기존 Wild Grass E를 사용합니다.

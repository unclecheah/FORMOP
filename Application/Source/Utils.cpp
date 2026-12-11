//chinykian
//last updated: 20 Oct 2024
#include "Utils.h"

Color HexToColor(unsigned hexColor)
{
	return Color{ ((hexColor >> 16) & 0xFF) / 255.f,
				  ((hexColor >> 8) & 0xFF) / 255.f,
				  (hexColor & 0xFF) / 255.f };
}

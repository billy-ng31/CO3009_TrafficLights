#include "lcd_display.h"
#include "button.h"
#include <stdio.h>

void lcd_display_update(void) {
    char temp[30];   // Buffer tạm để format
    char line1[30];  // Tăng kích thước lên 30 để tránh tràn
    char line2[30];

    // Chế độ xem Nhiệt độ / Độ ẩm
	if (is_env_display == 1) {
		sprintf(temp, "    H%%:%02d.%d %%", value_x10[0]/10, value_x10[0]%10);
		sprintf(line1, "%-16s", temp);

		sprintf(temp, "    T :%02d.%d C", value_x10[1]/10, value_x10[1]%10);
		sprintf(line2, "%-16s", temp);

		lcd_goto_XY(0, 0); lcd_send_string(line1);
		lcd_goto_XY(1, 0); lcd_send_string(line2);
		return;
	}

    // Lấy trạng thái nhấn giữ nút
    char b0[5] = "B0", b1[5] = "B1", b2[5] = "B2", b3[5] = "B3";
    if (is_button_holding_1s(BTN_1A)) sprintf(b0, "B0p");
    if (is_button_holding_1s(BTN_1B)) sprintf(b1, "B1p");
    if (is_button_holding_1s(BTN_2A)) sprintf(b2, "B2p");

    switch (system_mode) {
		case MODE_AUTO: {
			char c1 = 'R', c2 = 'G';
			// Đổi chữ cái hiển thị theo trạng thái thực tế
			if (fsm_auto_state == 1) c2 = 'Y';
			else if (fsm_auto_state == 2) { c1 = 'G'; c2 = 'R'; }
			else if (fsm_auto_state == 3) { c1 = 'Y'; c2 = 'R'; }

			sprintf(temp, "%c%02d %spMan%spYel", c1, lane1_time_left, b0, b2);
			sprintf(line1, "%-16s", temp);

			sprintf(temp, "%c%02d %spTun%s T/H", c2, lane2_time_left, b1, b3);
			sprintf(line2, "%-16s", temp);
			break;
		}

        case MODE_MANUAL:
            sprintf(temp, "R-- %sp AUTO   ", b0);
            sprintf(line1, "%-16s", temp);

            sprintf(temp, "G-- %s  DOI Lane ", b0);
            sprintf(line2, "%-16s", temp);
            break;

        case MODE_YEL_BLINK:
            sprintf(temp, "Y-- %sp AUTO   ", b2);
            sprintf(line1, "%-16s", temp);

            sprintf(line2, "Y--             ");
            break;

        case MODE_TUNING:
			// Nếu chưa SET và đang ở nhịp TẮT -> Hiển thị dấu --
			if (is_tuning_set == 0 && tuning_blink_flag == -1) {
				sprintf(temp, "R-- %spSet %s +  ", b0, b2);
				sprintf(line1, "%-16s", temp);

				sprintf(temp, "G-- %spAut %s -  ", b1, b3);
				sprintf(line2, "%-16s", temp);
			}
			// Còn lại (Đang sáng, hoặc Đã SET) -> Hiển thị số cố định
			else {
				sprintf(temp, "R%02d %spSet %s + ", temp_red, b0, b2);
				sprintf(line1, "%-16s", temp);

				sprintf(temp, "G%02d %spAut %s - ", temp_green, b1, b3);
				sprintf(line2, "%-16s", temp);
			}
			break;

        default:
            break;
    }

    lcd_goto_XY(0, 0); lcd_send_string(line1);
    lcd_goto_XY(1, 0); lcd_send_string(line2);
}

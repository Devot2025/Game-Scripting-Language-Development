obj twice(obj value) {
	return value * 2;
}

name REPEAT_ONCE_TEST:once {}
name REPEAT_COUNT_TEST:repeat=2 {}
name REPEAT_ZERO_TEST:repeat=0 {}
name REPEAT_UNSPECIFIED_TEST:repeat {}
name REPEAT_DEFAULT_TEST {}

name PIPELINE_TEST {
	start {
		obj pass = true;
		obj total = 1 + 2 * 3;
		obj index = 0;
		obj message = "same";

		if (twice(total) != 14) {
			pass = false;
		}

		while (index < 3) {
			index += 1;
		}

		if (index != 3) {
			pass = false;
		}
		if (1.5 + 0.5 != 2.0) {
			pass = false;
		}

		if (message != "different") {
			pass = true;
		}
		else {
			pass = false;
		}

		if (message == "same") {
			pass = true;
		}
		else {
			pass = false;
		}

		obj logical_and_value = true && true;
		obj logical_or_value = false || true;
		if (logical_and_value != true || logical_or_value != true) {
			pass = false;
		}

		obj logical_and_count = 0;
		if (true && (logical_and_count += 1) == 1) {
		}
		else {
			pass = false;
		}
		if (false && (logical_and_count += 1) == 2) {
			pass = false;
		}
		if (logical_and_count != 1) {
			pass = false;
		}

		obj logical_or_count = 0;
		if (true || (logical_or_count += 1) == 1) {
		}
		else {
			pass = false;
		}
		if (false || (logical_or_count += 1) == 1) {
		}
		else {
			pass = false;
		}
		if (logical_or_count != 1 || (true && false)) {
			pass = false;
		}

		obj choice = 0;
		obj side_effect = 0;
		obj selector = 2;
		choice = selector ?? 11, 22, 33;
		if (choice != 22) {
			pass = false;
		}
		if (selector != 2) {
			pass = false;
		}
		choice = 1 ?? 11, 22, 33;
		if (choice != 11) {
			pass = false;
		}
		choice = 2 ?? 11, 22, 33;
		if (choice != 22) {
			pass = false;
		}
		choice = 1.7 ?? 11, 22;
		if (choice != 11) {
			pass = false;
		}
		choice = 0 ?? 11, 22;
		if (choice != 0) {
			pass = false;
		}
		choice = -1 ?? 11, 22;
		if (choice != 0) {
			pass = false;
		}
		choice = 3 ?? 11, 22;
		if (choice != 0) {
			pass = false;
		}
		choice = 1 ?? 11, (side_effect = side_effect + 1);
		if (side_effect != 0) {
			pass = false;
		}
		choice = 2 ?? 11, (side_effect = side_effect + 1);
		if (choice != 1) {
			pass = false;
		}
		if (side_effect != 1) {
			pass = false;
		}

		choice = true ? 1 : 0;
		if (choice != 1) {
			pass = false;
		}
		choice = 2 > 3 ? 10 : 20;
		if (choice != 20) {
			pass = false;
		}
		choice = true ? (false ? 1 : 2) : 3;
		if (choice != 2) {
			pass = false;
		}
		choice = true ? 7 : (side_effect = side_effect + 1);
		if (choice != 7) {
			pass = false;
		}
		if (side_effect != 1) {
			pass = false;
		}
		choice = true ? (side_effect = side_effect + 1, 7) : 0;
		if (choice != 7) {
			pass = false;
		}
		if (side_effect != 2) {
			pass = false;
		}

		obj for_total = 0;
		for (obj for_index = 0; for_index < 4; ++for_index) {
			for_total += for_index;
		}
		if (for_total != 6) {
			pass = false;
		}

		obj nested_for_count = 0;
		for (obj outer_for_index = 0; outer_for_index < 2; ++outer_for_index) {
			for (obj inner_for_index = 0; inner_for_index < 3; ++inner_for_index) {
				nested_for_count += 1;
			}
		}
		if (nested_for_count != 6) {
			pass = false;
		}

		obj for_items = {2, 3, 5};
		obj for_item_total = 0;
		obj for_item_count = 0;
		for (obj for_item in for_items) {
			for_item_total += for_item;
			for_item_count += 1;
		}
		if (for_item_total != 10 || for_item_count != 3) {
			pass = false;
		}

		obj empty_items = {};
		obj empty_item_count = 0;
		for (obj empty_item in empty_items) {
			empty_item_count += 1;
		}
		if (empty_item_count != 0) {
			pass = false;
		}

		obj break_outer_count = 0;
		obj break_after_inner_count = 0;
		while (break_outer_count < 3) {
			break_outer_count += 1;
			if (break_outer_count == 2) {
				while (true) {
					break;
				}
			}
			break_after_inner_count += 1;
			if (break_outer_count == 2) {
				break;
			}
		}
		if (break_outer_count != 2 || break_after_inner_count != 2) {
			pass = false;
		}

		obj for_break_count = 0;
		for (obj for_break_index = 0; for_break_index < 5; ++for_break_index) {
			for_break_count += 1;
			if (for_break_index == 1) {
				break;
			}
		}
		if (for_break_count != 2) {
			pass = false;
		}

		obj for_in_break_count = 0;
		for (obj for_in_break_item in for_items) {
			for_in_break_count += 1;
			break;
		}
		if (for_in_break_count != 1) {
			pass = false;
		}

		obj switch_value = 2;
		obj switch_result = 0;
		switch (switch_value) {
			case 1, 2, 3:
				switch_result = 20;
				break;
			case "":
				switch_result = 30;
				break;
			case 200.0:
				switch_result = 40;
				break;
			default:
				switch_result = 50;
		}
		if (switch_result != 20) {
			pass = false;
		}

		switch_value = "";
		switch_result = 0;
		switch (switch_value) {
			case 1, 2, 3: switch_result = 20; break;
			case "": switch_result = 30; break;
			case 200.0: switch_result = 40; break;
			default: switch_result = 50;
		}
		if (switch_result != 30) {
			pass = false;
		}

		switch_value = 200.0;
		switch_result = 0;
		switch (switch_value) {
			case 1, 2, 3: switch_result = 20; break;
			case "": switch_result = 30; break;
			case 200.0: switch_result = 40; break;
			default: switch_result = 50;
		}
		if (switch_result != 40) {
			pass = false;
		}

		switch_value = 9;
		switch_result = 0;
		switch (switch_value) {
			case 1, 2, 3: switch_result = 20; break;
			case "": switch_result = 30; break;
			case 200.0: switch_result = 40; break;
			default: switch_result = 50;
		}
		if (switch_result != 50) {
			pass = false;
		}

		switch_result = 0;
		switch (1) {
			case 1: switch_result = 1;
			case 2: switch_result += 1; break;
		}
		if (switch_result != 2) {
			pass = false;
		}

		obj switch_loop_count = 0;
		while (switch_loop_count < 1) {
			switch (1) {
				case 1: break;
			}
			switch_loop_count += 1;
			break;
		}
		if (switch_loop_count != 1) {
			pass = false;
		}

		obj all_break_while_count = 0;
		while (all_break_while_count < 3) {
			all_break_while_count += 1;
			while (true) {
				abreak;
			}
			all_break_while_count += 10;
		}
		if (all_break_while_count != 1) {
			pass = false;
		}

		obj all_break_for_count = 0;
		for (obj all_break_outer = 0; all_break_outer < 3; ++all_break_outer) {
			for (obj all_break_inner = 0; all_break_inner < 3; ++all_break_inner) {
				all_break_for_count += 1;
				abreak;
			}
			all_break_for_count += 10;
		}
		if (all_break_for_count != 1) {
			pass = false;
		}

		obj all_break_switch_count = 0;
		while (all_break_switch_count < 3) {
			switch (1) {
				case 1:
					all_break_switch_count += 1;
					abreak;
			}
			all_break_switch_count += 10;
		}
		if (all_break_switch_count != 1) {
			pass = false;
		}

		if (pass) {
			__write__(stdout, "PIPELINE_PASS\n");
		}
		else {
			__write__(stdout, "PIPELINE_FAIL\n");
		}
	}
}

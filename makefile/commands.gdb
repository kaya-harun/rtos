define upload
	file final.elf
	delete breakpoints	
	monitor reset init
	monitor flash write_image erase final.elf
	monitor reset halt
	break main
end

#include <stdio.h>
#include <ApplicationServices/ApplicationServices.h>
#include <unistd.h>

void simulate_click() {
	// Gets the mouse location on the display
	CGEventRef evLoc = CGEventCreate(NULL);
	if (evLoc == NULL){
		printf("Failed to create a new Quartz event");
		return;
	}
	CGPoint mouseCoord = CGEventGetLocation(evLoc);
	CFRelease(evLoc);

	// Creates the events of downclik and upclick
	CGEventRef clickDown = CGEventCreateMouseEvent(NULL, kCGEventLeftMouseDown, mouseCoord, kCGMouseButtonLeft);
	CGEventRef clickUp = CGEventCreateMouseEvent(NULL, kCGEventLeftMouseUp, mouseCoord, kCGMouseButtonLeft);
	if (clickDown == NULL || clickUp == NULL) {
		printf("Something went wrong in creation of click-down event or click-up event!");
		return;
	}

	// Sends the event to the OS
	CGEventPost(kCGHIDEventTap, clickDown);
	usleep(10000);
	CGEventPost(kCGHIDEventTap, clickUp);

	// Frees the memory preallocated for the events
	CFRelease(clickDown);
	CFRelease(clickUp); 
}

int main() {
	// little break 
	printf("autoclicker starts in 10 seconds\n");
	usleep(10000000);

	// loop for the clicks
	for (int i = 0; i < 10; i++) {
		simulate_click();
		usleep(1000000);
	}

	printf("Done!!\n");
	return 0;
}

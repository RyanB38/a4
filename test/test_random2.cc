// visual test of randomness
// different queues used for extracts/inserts on each row of the image
// this tests if random seeding is used
#include "RandomQ.h"
#include <CImg.h>

using namespace cimg_library;

int main() {
	// create an image object with black background
	const int szX=1000, szY=800;  // window size = number of items in queue
	CImg<unsigned char> myimg(szX, szY, 1, 3, 0);
	unsigned char red[] = {255, 0, 0};

		// RandomQ
	IQueue<int> * rq; // interface

	for (int i=0; i<szX; i++) {  // for each row
		rq = new RandomQ<int>();  // initialize queue
		// populate with values
		for (int i=0; i<szX; i++) {
			rq->enqueue(i);
		}
		
		for (int j=0; j<50; j++) {  // draw 50 pixels per row
			int item=0;
			rq->dequeue(item);   // extract an item randomly
			myimg.draw_point(item,i, red);  // draw item as coordinate
			rq->enqueue(item);  // put item back
		}
		delete rq;
	}
    
    // Display the image in a window
    CImgDisplay main_disp(myimg, "RandomQ extracts");

    // Keep the window open until the user closes it
    while (!main_disp.is_closed()) {
        main_disp.wait();
    }

    return 0;
}

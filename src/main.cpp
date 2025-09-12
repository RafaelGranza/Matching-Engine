#include "data_structures/order_book.hpp"
#include "types/tick_price.hpp"


#include <iostream>
#include <thread>
#include <array>



int64_t timestamp(){
    return  std::chrono::duration_cast<std::chrono::microseconds>(
                std::chrono::system_clock::now().time_since_epoch()
            ).count()/100;
}


using namespace gume;

int main() {
    // gume::circular_buffer_snapshot<gume::tick_price<>, 256, -1> cbs(timestamp());
    // for(int i = 0; i< 1000; i++) {
    //     cbs.push(gume::tick_price<>(i), timestamp());
    // }

    // for(int i = 0; i< 255; i++) {
    //     std::cout << cbs.front() << std::endl;
    //     cbs.pop(timestamp());
    // }

    // cbs.push(gume::tick_price<>(42), timestamp());
    
    // std::this_thread::sleep_for(std::chrono::seconds(1));
    
    // std::cout << cbs << std::endl;

    // auto t = timestamp();
    // cbs.pop(t-2);
    // cbs.pop(t+1);
    // cbs.pop(t+2);
    // cbs.recover_from_snapshot({gume::tick_price<>(1),gume::tick_price<>(2),gume::tick_price<>(3)}, t);

    // std::cout << cbs << std::endl;
    
    
    
    order_book ob;
    const tick_price<100> tp(10);
    const book_order bo(0, 7);
    const book_order bo2(0, 8);

    ob.push_ask(tp, bo);
    ob.push_ask(tp, bo2);
    ob.push_ask(tp-.05, bo2);

    ob.push_bid(tp-5, bo);
    ob.push_bid(tp-4.9, bo);

    std::cout << ob << std::endl;
    std::cout << "SPREAD: " << ob.spread() << std::endl;
}
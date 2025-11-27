#include "libraries.h"

// Глобальные контейнеры для хранения данных
vector<shared_ptr<class User>> allUsers;
vector<shared_ptr<class Order>> allOrders;
vector<shared_ptr<class Courier>> allCouriers;

class User {
protected:
    int user_id;
    string name;
    string phone;
public:
    User(int id, string name, string phone)
        :user_id(id), name(name), phone(phone) {
    }

    virtual ~User() {
        cout << "User: " << name << " (ID: " << user_id << ") destroyed.\n";
    }

    virtual void login() = 0;
    virtual void logout() = 0;
    virtual void showMenu() = 0;

    string getName() const {
        return name;
    }

    int getId() const {
        return user_id;
    }

    string getPhone() const {
        return phone;
    }

    bool verification(const string& login, const string& password) const {
        return login == name && password == phone;
    }
};

class Order {
private:
    int order_id;
    string status;
    double price = 0.0;
    string sendersAddress;
    string destAddress;
    string contactName;
    string contactPhone;
    string deliveryType;
    string paymentMethod;
    bool isPaid = false;
    string trackNumber;
    int assignedCourierId = -1;
    string orderDate;
    string cancellationReason;
    bool isCancelled = false;
    int customerId = -1;

public:
    Order(int id, string address, int custId = -1)
        : order_id(id), destAddress(address), status("Created"), customerId(custId) {
        generateTrackingNumber();
    }

    ~Order() {
        cout << "Order #" << order_id << " destroyed. Final status: "
            << status << ". Tracking: " << trackNumber << endl;
    }

    void updateStatus(const string& newStatus) {
        string oldStatus = status;
        status = newStatus;
        cout << "Status of the order #" << order_id << " has been changed from '"
            << oldStatus << "' to '" << status << "'" << endl;

        // Автоматические действия при изменении статуса
        if (newStatus == "Delivered") {
            cout << "Order #" << order_id << " has been successfully delivered!" << endl;
        }
        else if (newStatus == "Cancelled") {
            cout << "Order #" << order_id << " has been cancelled. Reason: " << cancellationReason << endl;
        }
    }

    string getStatus() const { return status; }
    int getId() const { return order_id; }
    int getCustomerId() const { return customerId; }

    void setDimensions(double length, double width, double height, double weight) {}

    void setSenderAddress(const string& address) {
        sendersAddress = address;
    }

    void setDestAddress(const string& address) {
        destAddress = address;
    }

    void setContactInfo(const string& name, const string& phone) {
        contactName = name;
        contactPhone = phone;
    }

    void setDeliveryType(const string& type) {
        deliveryType = type;
    }

    void setPaymentMethod(const string& method) {
        paymentMethod = method;
    }

    void setPrice(double p) {
        price = p;
    }

    bool pay(const string& payerName, const string& payerPhone, double amount) {
        bool nameMatch = (!contactName.empty() && payerName == contactName);
        bool phoneMatch = (!contactPhone.empty() && payerPhone == contactPhone);
        bool amountMatch = (amount == price);

        if (nameMatch && phoneMatch && amountMatch) {
            isPaid = true;
            updateStatus("Paid");
            return true;
        }
        return false;
    }

    void generateTrackingNumber() {
        trackNumber = "TRK-" + to_string(order_id) + "-" + to_string(rand() % 10000);
    }

    double getPrice() const { return price; }
    string getTrackingNumber() const { return trackNumber; }
    bool getIsPaid() const { return isPaid; }
    string getDeliveryType() const { return deliveryType; }
    string getPaymentMethod() const { return paymentMethod; }
    string getContactName() const { return contactName; }
    string getContactPhone() const { return contactPhone; }
    string getSenderAddress() const { return sendersAddress; }
    string getDestAddress() const { return destAddress; }

    void assignCourier(int courierId) {
        assignedCourierId = courierId;
        updateStatus("Assigned to courier");
    }

    int getAssignedCourierId() const {
        return assignedCourierId;
    }

    void setOrderDate(const string& date) {
        orderDate = date;
    }

    string getOrderDate() const {
        return orderDate;
    }

    void cancelOrder(const string& reason) {
        isCancelled = true;
        cancellationReason = reason;
        updateStatus("Cancelled");
    }

    bool getIsCancelled() const {
        return isCancelled;
    }

    string getCancellationReason() const {
        return cancellationReason;
    }

    void displayInfo() const {
        cout << "\n=== ORDER INFORMATION ===" << endl;
        cout << "Order ID: " << order_id << endl;
        cout << "Status: " << status << endl;
        cout << "From: " << sendersAddress << endl;
        cout << "To: " << destAddress << endl;
        cout << "Contact: " << contactName << " (" << contactPhone << ")" << endl;
        cout << "Delivery Type: " << deliveryType << endl;
        cout << "Payment Method: " << paymentMethod << endl;
        cout << "Price: " << price << " rubles" << endl;
        cout << "Paid: " << (isPaid ? "Yes" : "No") << endl;
        cout << "Tracking: " << trackNumber << endl;
        cout << "Assigned Courier ID: " << (assignedCourierId != -1 ? to_string(assignedCourierId) : "Not assigned") << endl;
        cout << "Customer ID: " << (customerId != -1 ? to_string(customerId) : "Unknown") << endl;
        cout << "Order Date: " << orderDate << endl;
    }

    // Новый метод для получения всех возможных статусов
    static vector<string> getAvailableStatuses() {
        return {
            "Created",
            "Paid",
            "Processing",
            "Assigned to courier",
            "Picked up",
            "In transit",
            "Out for delivery",
            "Delivered",
            "Failed delivery",
            "Cancelled"
        };
    }

    // Проверка возможности перехода к новому статусу
    bool canChangeToStatus(const string& newStatus) const {
        vector<string> availableStatuses = getAvailableStatuses();

        // Находим текущую позицию статуса
        auto currentIt = find(availableStatuses.begin(), availableStatuses.end(), status);
        auto newIt = find(availableStatuses.begin(), availableStatuses.end(), newStatus);

        if (currentIt == availableStatuses.end() || newIt == availableStatuses.end()) {
            return false; // Неизвестный статус
        }

        // Разрешаем любой переход, но можно добавить логику ограничений
        return true;
    }
};

class Customer : virtual public User {
protected:
    string address;

public:
    Customer(int id, string name, string phone, string address)
        : User(id, name, phone), address(address) {
    }

    ~Customer() {
        cout << "Customer: " << name << " (ID: " << user_id << ") destroyed.\n";
    }

    shared_ptr<Order> placeOrder() {
        cout << "\n=== CREATE NEW ORDER ===" << endl;

        int orderId = allOrders.empty() ? 1001 : allOrders.back()->getId() + 1;

        string fromAddress, toAddress;
        string contactName, contactPhone;
        int deliveryChoice, paymentChoice;

        cin.ignore();
        cout << "Sender address: ";
        getline(cin, fromAddress);
        cout << "Destination address: ";
        getline(cin, toAddress);
        cout << "Contact name: ";
        getline(cin, contactName);
        cout << "Contact phone: ";
        getline(cin, contactPhone);

        cout << "\nDelivery type:\n1. Standard (200 rub)\n2. Express (400 rub)\nChoice: ";
        cin >> deliveryChoice;

        cout << "\nPayment method:\n1. Online\n2. Cash\nChoice: ";
        cin >> paymentChoice;

        auto newOrder = make_shared<Order>(orderId, toAddress, user_id);
        newOrder->setSenderAddress(fromAddress);
        newOrder->setDestAddress(toAddress);
        newOrder->setContactInfo(contactName, contactPhone);
        newOrder->setDeliveryType(deliveryChoice == 2 ? "express" : "standard");
        newOrder->setPaymentMethod(paymentChoice == 1 ? "online" : "cash");
        newOrder->setPrice(deliveryChoice == 2 ? 400 : 200);

        // Set current date using localtime_s
        time_t now = time(0);
        struct tm localtm;
        localtime_s(&localtm, &now);
        string date = to_string(1900 + localtm.tm_year) + "-" +
            to_string(1 + localtm.tm_mon) + "-" +
            to_string(localtm.tm_mday);
        newOrder->setOrderDate(date);

        // Process online payment
        if (paymentChoice == 1) {
            cout << "Processing online payment of " << newOrder->getPrice() << " rubles..." << endl;
            if (newOrder->pay(contactName, contactPhone, newOrder->getPrice())) {
                cout << "Payment successful!" << endl;
                newOrder->updateStatus("Processing");
            }
            else {
                cout << "Payment failed!" << endl;
                return nullptr;
            }
        }
        else {
            newOrder->updateStatus("Awaiting payment");
        }

        allOrders.push_back(newOrder);
        cout << "Order created successfully! Tracking number: " << newOrder->getTrackingNumber() << endl;
        return newOrder;
    }

    void viewMyOrders() {
        cout << "\n=== MY ORDERS ===" << endl;
        bool found = false;

        for (const auto& order : allOrders) {
            if (order->getCustomerId() == user_id) {
                found = true;
                order->displayInfo();
                cout << "------------------------" << endl;
            }
        }

        if (!found) {
            cout << "No orders found." << endl;
        }
    }

    void trackOrder() {
        int orderId;
        cout << "Enter order ID to track: ";
        cin >> orderId;

        for (const auto& order : allOrders) {
            if (order->getId() == orderId && order->getCustomerId() == user_id) {
                cout << "\n=== ORDER TRACKING ===" << endl;
                cout << "Order ID: " << order->getId() << endl;
                cout << "Status: " << order->getStatus() << endl;
                cout << "Tracking: " << order->getTrackingNumber() << endl;
                cout << "Delivery to: " << order->getDestAddress() << endl;
                cout << "Last update: " << order->getOrderDate() << endl;
                return;
            }
        }
        cout << "Order not found!" << endl;
    }

    void login() override {
        cout << "Customer " << name << " logged into the system!\n";
    }

    void logout() override {
        cout << "Customer " << name << " logged out of the system!\n";
    }

    void showMenu() override {
        int choice;
        do {
            cout << "\n=== CUSTOMER MENU ===" << endl;
            cout << "1. Place New Order" << endl;
            cout << "2. View My Orders" << endl;
            cout << "3. Track Order" << endl;
            cout << "4. View Profile" << endl;
            cout << "5. Logout" << endl;
            cout << "Choice: ";
            cin >> choice;

            switch (choice) {
            case 1: placeOrder(); break;
            case 2: viewMyOrders(); break;
            case 3: trackOrder(); break;
            case 4:
                cout << "\n=== MY PROFILE ===" << endl;
                cout << "Name: " << name << endl;
                cout << "ID: " << user_id << endl;
                cout << "Phone: " << phone << endl;
                cout << "Address: " << address << endl;
                break;
            case 5: logout(); break;
            default: cout << "Invalid choice!" << endl;
            }
        } while (choice != 5);
    }

    string getAddress() const {
        return address;
    }
};

class Courier : virtual public User {
protected:
    string status;
    string deliveryType;
    int currentOrderId = -1;

public:
    Courier(int id, string name, string phone)
        : User(id, name, phone), status("available"), deliveryType("both") {
    }

    ~Courier() {
        cout << "Courier " << name << " destroyed. Status: " << status << endl;
    }

    void viewAssignedOrders() {
        cout << "\n=== MY ASSIGNED ORDERS ===" << endl;
        bool found = false;

        for (const auto& order : allOrders) {
            if (order->getAssignedCourierId() == user_id) {
                found = true;
                order->displayInfo();
                cout << "------------------------" << endl;
            }
        }

        if (!found) {
            cout << "No assigned orders." << endl;
        }
    }

    void updateOrderStatus() {
        int orderId;
        cout << "Enter order ID: ";
        cin >> orderId;

        // Поиск заказа
        shared_ptr<Order> targetOrder;
        for (auto& order : allOrders) {
            if (order->getId() == orderId && order->getAssignedCourierId() == user_id) {
                targetOrder = order;
                break;
            }
        }

        if (!targetOrder) {
            cout << "Order not found or not assigned to you!" << endl;
            return;
        }

        // Показать текущий статус
        cout << "Current status: " << targetOrder->getStatus() << endl;

        // Показать доступные статусы
        vector<string> availableStatuses = Order::getAvailableStatuses();
        cout << "\nAvailable statuses:" << endl;
        for (int i = 0; i < availableStatuses.size(); i++) {
            cout << i + 1 << ". " << availableStatuses[i] << endl;
        }

        int statusChoice;
        cout << "Select new status: ";
        cin >> statusChoice;

        if (statusChoice < 1 || statusChoice > availableStatuses.size()) {
            cout << "Invalid choice!" << endl;
            return;
        }

        string newStatus = availableStatuses[statusChoice - 1];

        // Проверить возможность изменения статуса
        if (!targetOrder->canChangeToStatus(newStatus)) {
            cout << "Cannot change status from '" << targetOrder->getStatus()
                << "' to '" << newStatus << "'" << endl;
            return;
        }

        // Обновить статус
        targetOrder->updateStatus(newStatus);

        // Обновить статус курьера
        if (newStatus == "Delivered" || newStatus == "Cancelled" || newStatus == "Failed delivery") {
            status = "available";
            currentOrderId = -1;
            cout << "You are now available for new orders." << endl;
        }
        else {
            status = "busy";
            currentOrderId = orderId;
        }

        // Обновить дату заказа
        time_t now = time(0);
        struct tm localtm;
        localtime_s(&localtm, &now);
        string date = to_string(1900 + localtm.tm_year) + "-" +
            to_string(1 + localtm.tm_mon) + "-" +
            to_string(localtm.tm_mday);
        targetOrder->setOrderDate(date);
    }

    void setStatus(const string& newStatus) {
        status = newStatus;
    }

    string getStatus() const {
        return status;
    }

    void setDeliveryType(const string& type) {
        deliveryType = type;
    }

    string getDeliveryType() const {
        return deliveryType;
    }

    void setCurrentOrderId(int orderId) {
        currentOrderId = orderId;
    }

    int getCurrentOrderId() const {
        return currentOrderId;
    }

    bool isAvailable() const {
        return status == "available";
    }

    bool canHandleDeliveryType(const string& type) const {
        return deliveryType == "both" || deliveryType == type;
    }

    void login() override {
        cout << "Courier " << name << " logged into the system!\n";
    }

    void logout() override {
        cout << "Courier " << name << " logged out of the system!\n";
    }

    void showMenu() override {
        int choice;
        do {
            cout << "\n=== COURIER MENU ===" << endl;
            cout << "1. View Assigned Orders" << endl;
            cout << "2. Update Order Status" << endl;
            cout << "3. View My Status" << endl;
            cout << "4. Change Availability" << endl;
            cout << "5. Mark as Available" << endl;
            cout << "6. Logout" << endl;
            cout << "Choice: ";
            cin >> choice;

            switch (choice) {
            case 1: viewAssignedOrders(); break;
            case 2: updateOrderStatus(); break;
            case 3:
                cout << "\n=== MY STATUS ===" << endl;
                cout << "Name: " << name << endl;
                cout << "ID: " << user_id << endl;
                cout << "Status: " << status << endl;
                cout << "Delivery Type: " << deliveryType << endl;
                cout << "Current Order: " << (currentOrderId != -1 ? to_string(currentOrderId) : "None") << endl;
                break;
            case 4:
                cout << "Set status (available/busy): ";
                cin >> status;
                break;
            case 5:
                status = "available";
                currentOrderId = -1;
                cout << "You are now available for new orders." << endl;
                break;
            case 6: logout(); break;
            default: cout << "Invalid choice!" << endl;
            }
        } while (choice != 6);
    }
};

class Operator : virtual public User {
public:
    Operator(int id, string name, string phone)
        : User(id, name, phone) {
    }

    ~Operator() {
        cout << "Operator: " << name << " destroyed.\n";
    }

    void viewAllOrders() {
        cout << "\n=== ALL ORDERS ===" << endl;
        if (allOrders.empty()) {
            cout << "No orders in system." << endl;
            return;
        }

        for (const auto& order : allOrders) {
            order->displayInfo();
            cout << "------------------------" << endl;
        }
    }

    void viewAvailableOrders() {
        cout << "\n=== AVAILABLE ORDERS FOR ASSIGNMENT ===" << endl;
        bool found = false;

        for (const auto& order : allOrders) {
            if (order->getAssignedCourierId() == -1 &&
                order->getStatus() != "Delivered" &&
                order->getStatus() != "Cancelled") {
                found = true;
                cout << "Order ID: " << order->getId()
                    << " | Status: " << order->getStatus()
                    << " | Delivery Type: " << order->getDeliveryType()
                    << " | Destination: " << order->getDestAddress() << endl;
            }
        }

        if (!found) {
            cout << "No available orders for assignment." << endl;
        }
    }

    void viewAvailableCouriers() {
        cout << "\n=== AVAILABLE COURIERS ===" << endl;
        bool found = false;

        for (const auto& courier : allCouriers) {
            if (courier->isAvailable()) {
                found = true;
                cout << "Courier ID: " << courier->getId()
                    << " | Name: " << courier->getName()
                    << " | Delivery Type: " << courier->getDeliveryType() << endl;
            }
        }

        if (!found) {
            cout << "No available couriers." << endl;
        }
    }

    void assignCourier() {
        cout << "\n=== ASSIGN COURIER TO ORDER ===" << endl;

        // Показать доступные заказы
        viewAvailableOrders();

        // Показать доступных курьеров
        viewAvailableCouriers();

        if (allOrders.empty() || allCouriers.empty()) {
            cout << "Cannot assign - no orders or couriers available." << endl;
            return;
        }

        int orderId, courierId;
        cout << "Enter order ID: ";
        cin >> orderId;
        cout << "Enter courier ID: ";
        cin >> courierId;

        // Поиск заказа
        shared_ptr<Order> targetOrder;
        for (auto& order : allOrders) {
            if (order->getId() == orderId) {
                targetOrder = order;
                break;
            }
        }

        // Поиск курьера
        shared_ptr<Courier> targetCourier;
        for (auto& courier : allCouriers) {
            if (courier->getId() == courierId) {
                targetCourier = courier;
                break;
            }
        }

        if (!targetOrder) {
            cout << "Order with ID " << orderId << " not found!" << endl;
            return;
        }

        if (!targetCourier) {
            cout << "Courier with ID " << courierId << " not found!" << endl;
            return;
        }

        if (targetOrder->getAssignedCourierId() != -1) {
            cout << "Order is already assigned to courier ID: " << targetOrder->getAssignedCourierId() << endl;
            return;
        }

        if (!targetCourier->isAvailable()) {
            cout << "Courier is not available!" << endl;
            return;
        }

        // Проверить, может ли курьер обработать тип доставки
        if (!targetCourier->canHandleDeliveryType(targetOrder->getDeliveryType())) {
            cout << "Courier cannot handle this delivery type!" << endl;
            return;
        }

        // Назначить курьера
        targetOrder->assignCourier(courierId);
        targetCourier->setStatus("busy");
        targetCourier->setCurrentOrderId(orderId);

        cout << "Order #" << orderId << " successfully assigned to courier "
            << targetCourier->getName() << " (ID: " << courierId << ")" << endl;
    }

    void updateOrderStatus() {
        int orderId;
        cout << "Enter order ID: ";
        cin >> orderId;

        // Поиск заказа
        shared_ptr<Order> targetOrder;
        for (auto& order : allOrders) {
            if (order->getId() == orderId) {
                targetOrder = order;
                break;
            }
        }

        if (!targetOrder) {
            cout << "Order not found!" << endl;
            return;
        }

        // Показать текущий статус
        cout << "Current status: " << targetOrder->getStatus() << endl;

        // Показать доступные статусы
        vector<string> availableStatuses = Order::getAvailableStatuses();
        cout << "\nAvailable statuses:" << endl;
        for (int i = 0; i < availableStatuses.size(); i++) {
            cout << i + 1 << ". " << availableStatuses[i] << endl;
        }

        int statusChoice;
        cout << "Select new status: ";
        cin >> statusChoice;

        if (statusChoice < 1 || statusChoice > availableStatuses.size()) {
            cout << "Invalid choice!" << endl;
            return;
        }

        string newStatus = availableStatuses[statusChoice - 1];

        // Проверить возможность изменения статуса
        if (!targetOrder->canChangeToStatus(newStatus)) {
            cout << "Cannot change status from '" << targetOrder->getStatus()
                << "' to '" << newStatus << "'" << endl;
            return;
        }

        // Обновить статус
        targetOrder->updateStatus(newStatus);

        // Обновить дату заказа
        time_t now = time(0);
        struct tm localtm;
        localtime_s(&localtm, &now);
        string date = to_string(1900 + localtm.tm_year) + "-" +
            to_string(1 + localtm.tm_mon) + "-" +
            to_string(localtm.tm_mday);
        targetOrder->setOrderDate(date);

        // Если статус "Delivered", "Cancelled" или "Failed delivery", освободить курьера
        if ((newStatus == "Delivered" || newStatus == "Cancelled" || newStatus == "Failed delivery")
            && targetOrder->getAssignedCourierId() != -1) {
            int courierId = targetOrder->getAssignedCourierId();
            for (auto& courier : allCouriers) {
                if (courier->getId() == courierId) {
                    courier->setStatus("available");
                    courier->setCurrentOrderId(-1);
                    cout << "Courier #" << courierId << " has been set to available." << endl;
                    break;
                }
            }
        }
    }

    void cancelOrder() {
        int orderId;
        string reason;

        cout << "Enter order ID to cancel: ";
        cin >> orderId;

        // Поиск заказа
        shared_ptr<Order> targetOrder;
        for (auto& order : allOrders) {
            if (order->getId() == orderId) {
                targetOrder = order;
                break;
            }
        }

        if (!targetOrder) {
            cout << "Order not found!" << endl;
            return;
        }

        cout << "Enter cancellation reason: ";
        cin.ignore();
        getline(cin, reason);

        targetOrder->cancelOrder(reason);

        // Освободить курьера, если заказ был назначен
        if (targetOrder->getAssignedCourierId() != -1) {
            int courierId = targetOrder->getAssignedCourierId();
            for (auto& courier : allCouriers) {
                if (courier->getId() == courierId) {
                    courier->setStatus("available");
                    courier->setCurrentOrderId(-1);
                    cout << "Courier #" << courierId << " has been set to available." << endl;
                    break;
                }
            }
        }
    }

    void viewCouriers() {
        cout << "\n=== ALL COURIERS ===" << endl;
        if (allCouriers.empty()) {
            cout << "No couriers in system." << endl;
            return;
        }

        for (const auto& courier : allCouriers) {
            cout << "ID: " << courier->getId()
                << " | Name: " << courier->getName()
                << " | Status: " << courier->getStatus()
                << " | Available: " << (courier->isAvailable() ? "Yes" : "No")
                << " | Current Order: " << (courier->getCurrentOrderId() != -1 ? to_string(courier->getCurrentOrderId()) : "None")
                << " | Delivery Type: " << courier->getDeliveryType()
                << endl;
        }
    }

    void login() override {
        cout << "Operator " << name << " logged into the system!\n";
    }

    void logout() override {
        cout << "Operator " << name << " logged out of the system!\n";
    }

    void showMenu() override {
        int choice;
        do {
            cout << "\n=== OPERATOR MENU ===" << endl;
            cout << "1. View All Orders" << endl;
            cout << "2. View Available Orders" << endl;
            cout << "3. Assign Courier to Order" << endl;
            cout << "4. Update Order Status" << endl;
            cout << "5. Cancel Order" << endl;
            cout << "6. View All Couriers" << endl;
            cout << "7. View Available Couriers" << endl;
            cout << "8. Logout" << endl;
            cout << "Choice: ";
            cin >> choice;

            switch (choice) {
            case 1: viewAllOrders(); break;
            case 2: viewAvailableOrders(); break;
            case 3: assignCourier(); break;
            case 4: updateOrderStatus(); break;
            case 5: cancelOrder(); break;
            case 6: viewCouriers(); break;
            case 7: viewAvailableCouriers(); break;
            case 8: logout(); break;
            default: cout << "Invalid choice!" << endl;
            }
        } while (choice != 8);
    }
};

class Admin : public Courier, public Customer, public Operator {
public:
    Admin(int id, string name, string phone)
        : User(id, name, phone),
        Courier(id, name, phone),
        Customer(id, name, phone, "Admin Address"),
        Operator(id, name, phone) {
    }

    ~Admin() {
        cout << "Admin: " << name << " destroyed.\n";
    }

    // Административные методы
    void addEmployee() {
        int type, id;
        string name, phone;

        cout << "\n=== ADD EMPLOYEE ===" << endl;
        cout << "Employee type:\n1. Courier\n2. Operator\nChoice: ";
        cin >> type;

        id = allUsers.empty() ? 1 : allUsers.back()->getId() + 1;
        cout << "Name: ";
        cin >> name;
        cout << "Phone: ";
        cin >> phone;

        shared_ptr<User> newUser;

        switch (type) {
        case 1:
            newUser = make_shared<Courier>(id, name, phone);
            allCouriers.push_back(dynamic_pointer_cast<Courier>(newUser));
            cout << "Courier added successfully! ID: " << id << endl;
            break;
        case 2:
            newUser = make_shared<Operator>(id, name, phone);
            cout << "Operator added successfully! ID: " << id << endl;
            break;
        default:
            cout << "Invalid type!" << endl;
            return;
        }

        allUsers.push_back(newUser);
    }

    void viewAllUsers() {
        cout << "\n=== ALL USERS ===" << endl;
        if (allUsers.empty()) {
            cout << "No users in system." << endl;
            return;
        }

        for (const auto& user : allUsers) {
            cout << "ID: " << user->getId()
                << " | Name: " << user->getName()
                << " | Type: " << (dynamic_pointer_cast<Customer>(user) ? "Customer" :
                    dynamic_pointer_cast<Courier>(user) ? "Courier" :
                    dynamic_pointer_cast<Operator>(user) ? "Operator" : "Admin")
                << endl;
        }
    }

    void removeUser() {
        int userId;
        cout << "Enter user ID to remove: ";
        cin >> userId;

        // Нельзя удалить администратора
        if (userId == 1) {
            cout << "Cannot remove main administrator!" << endl;
            return;
        }

        // Поиск пользователя
        auto it = find_if(allUsers.begin(), allUsers.end(),
            [userId](const shared_ptr<User>& user) { return user->getId() == userId; });

        if (it != allUsers.end()) {
            // Проверяем, является ли пользователь курьером
            auto courier = dynamic_pointer_cast<Courier>(*it);
            if (courier) {
                // Удаляем курьера из списка курьеров
                auto courierIt = find(allCouriers.begin(), allCouriers.end(), courier);
                if (courierIt != allCouriers.end()) {
                    allCouriers.erase(courierIt);
                }

                // Освобождаем заказы, назначенные этому курьеру
                for (auto& order : allOrders) {
                    if (order->getAssignedCourierId() == userId) {
                        order->assignCourier(-1);
                        order->updateStatus("Waiting for courier assignment");
                    }
                }
            }

            // Удаляем пользователя из общего списка
            cout << "User " << (*it)->getName() << " (ID: " << userId << ") removed successfully." << endl;
            allUsers.erase(it);
        }
        else {
            cout << "User not found!" << endl;
        }
    }

    void manageUsers() {
        int choice;
        do {
            cout << "\n=== USER MANAGEMENT ===" << endl;
            cout << "1. View All Users" << endl;
            cout << "2. Add Employee" << endl;
            cout << "3. Remove User" << endl;
            cout << "4. Back" << endl;
            cout << "Choice: ";
            cin >> choice;

            switch (choice) {
            case 1: viewAllUsers(); break;
            case 2: addEmployee(); break;
            case 3: removeUser(); break;
            case 4: break;
            default: cout << "Invalid choice!" << endl;
            }
        } while (choice != 4);
    }

    void systemStats() {
        cout << "\n=== SYSTEM STATISTICS ===" << endl;
        cout << "Total Users: " << allUsers.size() << endl;
        cout << "Total Orders: " << allOrders.size() << endl;
        cout << "Total Couriers: " << allCouriers.size() << endl;

        int activeOrders = 0;
        int deliveredOrders = 0;
        int cancelledOrders = 0;

        for (const auto& order : allOrders) {
            if (order->getStatus() != "Delivered" && order->getStatus() != "Cancelled") {
                activeOrders++;
            }
            else if (order->getStatus() == "Delivered") {
                deliveredOrders++;
            }
            else if (order->getStatus() == "Cancelled") {
                cancelledOrders++;
            }
        }

        cout << "Active Orders: " << activeOrders << endl;
        cout << "Delivered Orders: " << deliveredOrders << endl;
        cout << "Cancelled Orders: " << cancelledOrders << endl;

        // Статистика по курьерам
        int availableCouriers = 0;
        for (const auto& courier : allCouriers) {
            if (courier->isAvailable()) {
                availableCouriers++;
            }
        }
        cout << "Available Couriers: " << availableCouriers << "/" << allCouriers.size() << endl;
    }

    void login() override {
        cout << "Admin " << name << " logged into the system with administrative privileges!\n";
    }

    void logout() override {
        cout << "Admin " << name << " logged out of the system!\n";
    }

    void showMenu() override {
        int choice;
        do {
            cout << "\n=== ADMIN MENU ===" << endl;
            cout << "1. User Management" << endl;
            cout << "2. System Statistics" << endl;
            cout << "3. Courier Functions" << endl;
            cout << "4. Customer Functions" << endl;
            cout << "5. Operator Functions" << endl;
            cout << "6. Logout" << endl;
            cout << "Choice: ";
            cin >> choice;

            switch (choice) {
            case 1: manageUsers(); break;
            case 2: systemStats(); break;
            case 3:
                // Используем функциональность курьера
                cout << "\n=== ADMIN: COURIER FUNCTIONS ===" << endl;
                Courier::showMenu();
                break;
            case 4:
                // Используем функциональность клиента
                cout << "\n=== ADMIN: CUSTOMER FUNCTIONS ===" << endl;
                Customer::showMenu();
                break;
            case 5:
                // Используем функциональность оператора
                cout << "\n=== ADMIN: OPERATOR FUNCTIONS ===" << endl;
                Operator::showMenu();
                break;
            case 6: logout(); break;
            default: cout << "Invalid choice!" << endl;
            }
        } while (choice != 6);
    }
};

// Функции для работы с системой
void initializeSampleData() {
    // Создаем администратора
    auto admin = make_shared<Admin>(1, "admin", "admin123");
    allUsers.push_back(admin);

    // Создаем оператора
    auto op = make_shared<Operator>(2, "operator", "op123");
    allUsers.push_back(op);

    // Создаем курьеров
    auto courier1 = make_shared<Courier>(3, "Peter", "1111");
    auto courier2 = make_shared<Courier>(4, "George", "2222");
    allUsers.push_back(courier1);
    allUsers.push_back(courier2);
    allCouriers.push_back(courier1);
    allCouriers.push_back(courier2);

    // Создаем клиентов
    auto customer1 = make_shared<Customer>(5, "John", "3333", "Moscow, Red Square");
    auto customer2 = make_shared<Customer>(6, "Anna", "4444", "St. Petersburg, Nevsky Prospect");
    allUsers.push_back(customer1);
    allUsers.push_back(customer2);

    // Создаем тестовые заказы
    auto order1 = make_shared<Order>(1001, "Moscow, Red Square", 5);
    order1->setSenderAddress("St. Petersburg, Nevsky Prospect");
    order1->setContactInfo("Ivan Petrov", "+7-912-345-67-89");
    order1->setDeliveryType("express");
    order1->setPaymentMethod("online");
    order1->setPrice(400);
    order1->updateStatus("Processing");
    allOrders.push_back(order1);

    auto order2 = make_shared<Order>(1002, "Kazan, Kremlin", 6);
    order2->setSenderAddress("Moscow, Tverskaya Street");
    order2->setContactInfo("Maria Sidorova", "+7-987-654-32-10");
    order2->setDeliveryType("standard");
    order2->setPaymentMethod("cash");
    order2->setPrice(200);
    order2->updateStatus("Awaiting payment");
    allOrders.push_back(order2);
}

void registerCustomer() {
    int id;
    string name, phone, address;

    cout << "\n=== CUSTOMER REGISTRATION ===" << endl;

    id = allUsers.empty() ? 1 : allUsers.back()->getId() + 1;
    cout << "Name: ";
    cin >> name;
    cout << "Phone: ";
    cin >> phone;
    cout << "Address: ";
    cin.ignore();
    getline(cin, address);

    auto newCustomer = make_shared<Customer>(id, name, phone, address);
    allUsers.push_back(newCustomer);
    cout << "Customer registered successfully! ID: " << id << endl;
    cout << "Please use your name and phone for login." << endl;
}

shared_ptr<User> loginUser() {
    string login, password;
    cout << "Login: ";
    cin >> login;
    cout << "Password: ";
    cin >> password;

    for (const auto& user : allUsers) {
        if (user->verification(login, password)) {
            return user;
        }
    }
    return nullptr;
}

void showMainMenu() {
    int choice;
    do {
        cout << "\n=== DELIVERY SERVICE SYSTEM ===" << endl;
        cout << "1. Login" << endl;
        cout << "2. Register as Customer" << endl;
        cout << "3. Exit" << endl;
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
        case 1: {
            auto user = loginUser();
            if (user) {
                user->login();
                user->showMenu();
            }
            else {
                cout << "Invalid credentials!" << endl;
            }
            break;
        }
        case 2:
            registerCustomer();
            break;
        case 3:
            cout << "Thank you for using our delivery service!" << endl;
            break;
        default:
            cout << "Invalid choice!" << endl;
        }
    } while (choice != 3);
}

int main() {
    srand(time(0)); // для генерации случайных чисел
    initializeSampleData();
    showMainMenu();
    return 0;
}
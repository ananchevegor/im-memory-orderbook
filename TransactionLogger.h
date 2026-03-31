class TransactionLogger {
    private:
        std::string filename;
    
    public:
        TransactionLogger(const std::string& fname = "transactions.csv");
        
        void logOrderCreated(int sellerId, const std::string& sellerName, 
                            int orderId, double price, int quantity, 
                            const std::string& currencyCode);
        
        void logOrderExecuted(int buyerId, const std::string& buyerName,
                             int orderId, double price, int quantity,
                             const std::string& currencyCode);
        
        void logBalanceChange(int userId, const std::string& userName,
                             const std::string& currencyCode,
                             double oldBalance, double newBalance);
};
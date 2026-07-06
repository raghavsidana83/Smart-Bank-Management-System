-- Admin login
CREATE TABLE adminn(
admin_id SERIAL PRIMARY KEY,
username VARCHAR(30) UNIQUE,
passwordd VARCHAR(30)
);

INSERT INTO adminn(username,passwordd)
VALUES
('adminn','1234');

SELECT * FROM adminn;

DELETE FROM adminn
WHERE admin_id =3;

SELECT * FROM adminn;

-- Customer details
 CREATE TABLE customers
(
customer_id SERIAL PRIMARY KEY,
namee VARCHAR(50),
phone VARCHAR(50),
email VARCHAR(50),
address VARCHAR(100)
);

SELECT  * FROM customers;

-- Accounts
CREATE TABLE accounts
(
account_id SERIAL PRIMARY KEY,
customer_id INT REFERENCES customers(customer_id),
account_number VARCHAR (20) UNIQUE,
account_type VARCHAR(50),
balance DECIMAL(10,2) DEFAULT 0
);

SELECT * FROM accounts;

-- Transactions
CREATE TABLE transactions
(
transaction_id SERIAL PRIMARY KEY,
account_id INT REFERENCES accounts(account_id),
transaction_type VARCHAR(20),
amount DECIMAL(10,2),
transaction_date TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

SELECT * FROM transactions;

INSERT INTO customers (namee,phone,email,address)
VALUES
('Rahul Sharma','8575834562','rahul@gmail.com','Delhi');

SELECT * FROM customers;

INSERT INTO accounts (customer_id,account_number,account_type,balance)
VALUES
(1,'SB100001','Savings',5000.00);

SELECT * FROM accounts;

INSERT INTO transactions (account_id,transaction_type,amount)
VALUES
(1,'Deposit','2000.00');

SELECT * FROM transactions;

UPDATE accounts 
SET balance= balance + 2000
WHERE account_id = 1;

SELECT * FROM accounts;

SELECT * FROM transactions;

INSERT INTO transactions (account_id,transaction_type,amount)
VALUES
(1,'Withdraw',1000.00);

UPDATE accounts
SET balance = balance - 100
WHERE account_id = 1;

SELECT * FROM accounts;

SELECT * FROM transactions;

UPDATE accounts
SET balance = balance - 900
WHERE account_id = 1;

SELECT * FROM accounts;

CREATE TABLE loans(
loan_id SERIAL PRIMARY KEY,
customer_id INT REFERENCES customers(customer_id),
loan_amount DECIMAL(10,2),
interest_rate DECIMAL(5,2),
loan_status VARCHAR(20)
);

INSERT INTO loans(customer_id,loan_amount,interest_rate,loan_status)
VALUES
(1,100000.00,8.5,'Approved')

SELECT * FROM loans;

CREATE TABLE beneficiaries(
beneficiary_id SERIAL PRIMARY KEY,
customer_id INT REFERENCES customers(customer_id),
beneficiary_name VARCHAR(50) NOT NULL,
account_number VARCHAR(20) NOT NULL,
bank_name VARCHAR(50),
ifsc_code VARCHAR(15)
);

INSERT INTO beneficiaries (customer_id,beneficiary_name,account_number,bank_name,ifsc_code)
VALUES
(1,'Rohan sharma','SB100002','Smart Bank','SBIN0001234')

SELECT * FROM beneficiaries;

CREATE TABLE atm_cards(
card_id SERIAL PRIMARY KEY,
account_id INT REFERENCES accounts(account_id),
card_number VARCHAR(16) UNIQUE NOT NULL,
expiry_date DATE,
cvv CHAR(3),
pin VARCHAR(4),
status VARCHAR(20) DEFAULT 'Active'
);

INSERT INTO atm_cards
(account_id,card_number,expiry_date,cvv,pin)
VALUES
(1,'1234567887654321','2030-12-31','123','1234');

SELECT * FROM atm_cards;

CREATE TABLE branches(
branch_id SERIAL PRIMARY KEY,
branch_name VARCHAR(50) NOT NULL,
city VARCHAR(50) NOT NULL,
state VARCHAR(50),
ifsc_code VARCHAR(15) UNIQUE NOT NULL,
contact_number VARCHAR(15),
manager_name VARCHAR(50)
);

INSERT INTO branches
(branch_name,city,state,ifsc_code,contact_number,manager_name)
VALUES
('Main Branch', 'Delhi', 'Delhi', 'SBIN0000001', '8765432109', 'Rajesh Kumar'),
('City Branch', 'Mumbai', 'Maharashtra', 'SBIN0000002' , '9876543211', 'Ankit Verma'),
('Central Branch', 'Jaipur', 'Maharashtra', 'SBIN00003', '8765432112', 'Ravi Singh');

SELECT * FROM branches;


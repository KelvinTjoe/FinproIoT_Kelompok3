-- !!===============!! --
-- !! CREATE TABLES !! --

CREATE TABLE IF NOT EXISTS items(
    id CHAR(8) PRIMARY KEY,
    name VARCHAR(255) NOT NULL,
    description TEXT,
    price DECIMAL(10, 2) NOT NULL,
    rack_location VARCHAR(20) NOT NULL,
    row_number INT NOT NULL,
    stock INT NOT NULL,
    last_updated TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

CREATE TABLE IF NOT EXISTS cart(
    id CHAR(8) UNIQUE,
    qty INT DEFAULT 1,
    FOREIGN KEY(id)
        REFERENCES items(id)
        ON DELETE CASCADE
);

-- !!=======================!! --
-- !! FUNCTION AND TRIGGERS !! --

CREATE OR REPLACE FUNCTION update_timestamp_func()
RETURNS TRIGGER AS $$
BEGIN
    NEW.last_updated = NOW();
    RETURN NEW;
END;
$$ LANGUAGE plpgsql;

CREATE TRIGGER set_timestamp_items
BEFORE UPDATE ON items
FOR EACH ROW
EXECUTE PROCEDURE update_timestamp_func();

-- !!===================!! --
-- !! DUMMY DATA INSERT !! --

INSERT INTO items VALUES
    ('itm-0001', 'Item #1', 'Dummy Item 1', 100000.00, 'Shelf 10', 5, 10),
    ('itm-0002', 'Second Item', 'Second Dummy', 4999.99, 'Shelf 10', 1, 100);

INSERT INTO cart VALUES
	('itm-0001');

UPDATE items
SET stock = items.stock - cart.qty
FROM cart
WHERE items.id = cart.id;

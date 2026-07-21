import json
import sys
import argparse


class InvalidIdException(Exception):
    """Exception raised when a Customer ID is invalid according to specifications."""
    pass


class InvalidPriceException(Exception):
    """Exception raised If price is invalid (e.g., negative)."""
    pass


class Customer:
    """
    Represents a customer in the Matamazon system.

    Required fields (per specification):
        - id (int): Unique non-negative integer identifier.
        - name (str): Customer name.
        - city (str): Customer city.
        - address (str): Customer shipping address.

    Exceptions:
        InvalidIdException: If 'id' is not valid according to the specification.

    Printing:
        Must support printing in the following format (example):
            Customer(id=42, name='Daniel Elgarici', city='Karmiel, address='123 Main Street')
        Exact formatting requirements appear in the assignment PDF.
    """

    def __init__(self, id, name, city, address):
        if not isinstance(id, int) or id < 0:
            raise InvalidIdException("Customer ID must be a non-negative integer.")
        self.id = id
        self.name = name
        self.city = city
        self.address = address

    def __str__(self):
        return f"Customer(id={self.id}, name='{self.name}', city='{self.city}', address='{self.address}')"

    def __repr__(self):
        return str(self)


class Supplier:
    """
    Represents a supplier in the Matamazon system.

    Required fields (per specification):
        - id (int): Unique non-negative integer identifier.
        - name (str): Supplier name.
        - city (str): Warehouse city (origin city for shipping).
        - address (str): Warehouse address.

    Exceptions:
        InvalidIdException: If 'id' is not valid according to the specification.

    Printing:
        Must support printing in the following format (example):
            Supplier(id=42, name='Yinon Goldshtein', city='Haifa, address='32 David Rose Street')
    """

    def __init__(self, id, name, city, address):
        if not isinstance(id, int) or id < 0:
            raise InvalidIdException("Supplier ID must be a non-negative integer.")
        self.id = id
        self.name = name
        self.city = city
        self.address = address

    def __str__(self):
        return f"Supplier(id={self.id}, name='{self.name}', city='{self.city}', address='{self.address}')"

    def __repr__(self):
        return str(self)


class Product:
    """
    Represents a product sold on the Matamazon website.

    Required fields (per specification):
        - id (int): Unique non-negative integer identifier.
        - name (str): Product name.
        - price (float): Non-negative price.
        - supplier_id (int): ID of the supplier that provides the product.
        - quantity (int): Non-negative quantity in stock.

    Exceptions:
        InvalidIdException:
            - If id/supplier_id/quantity is invalid per specification.
        InvalidPriceException:
            - If price is invalid (e.g., negative).

    Printing:
        Must support printing in the following format (example):
            Product(id=101, name='Harry Potter Cushion', price=29.99, supplier_id=42, quantity=555)
    """

    def __init__(self, id, name, price, supplier_id, quantity):
        if not isinstance(id, int) or id < 0:
            raise InvalidIdException("Product ID must be a non-negative integer.")
        if not isinstance(supplier_id, int) or supplier_id < 0:
            raise InvalidIdException("Supplier ID must be a non-negative integer.")
        if not isinstance(quantity, int) or quantity < 0:
            raise InvalidIdException("Quantity must be a non-negative integer.")
        if not isinstance(price, (int, float)) or price < 0:
            raise InvalidPriceException("Price must be a non-negative float.")

        self.id = id
        self.name = name
        self.price = price
        self.supplier_id = supplier_id
        self.quantity = quantity

    def __lt__(self, other):
        return self.price < other.price

    def __str__(self):
        return f"Product(id={self.id}, name='{self.name}', price={self.price}, supplier_id={self.supplier_id}, quantity={self.quantity})"

    def __repr__(self):
        return str(self)


class Order:
    """
    Represents a placed order.

    Required fields (per specification):
        - id (int): Unique non-negative integer identifier (assigned by the system).
        - customer_id (int): ID of the customer who placed the order.
        - product_id (int): ID of the ordered product.
        - quantity (int): Ordered quantity (non-negative integer).
        - total_price (float): Total price for the order (non-negative).

    Exceptions:
        InvalidIdException:
            - If one of the ID fields is invalid.
        InvalidPriceException:
            - If total_price is invalid.

    Printing:
        Must support printing in the following format (example):
            Order(id=1, customer_id=42, product_id=101, quantity=10, total_price=299.9)

    """

    def __init__(self, id, customer_id, product_id, quantity, total_price):
        if not isinstance(id, int) or id < 0:
            raise InvalidIdException("Order ID must be a non-negative integer.")
        if not isinstance(customer_id, int) or customer_id < 0:
            raise InvalidIdException("Customer ID must be a non-negative integer.")
        if not isinstance(product_id, int) or product_id < 0:
            raise InvalidIdException("Product ID must be a non-negative integer.")
        if not isinstance(quantity, int) or quantity < 0:
            raise InvalidIdException("Quantity must be a non-negative integer.")
        if not isinstance(total_price, (int, float)) or total_price < 0:
            raise InvalidPriceException("Total Price must be a non-negative float.")

        self.id = id
        self.customer_id = customer_id
        self.product_id = product_id
        self.quantity = quantity
        self.total_price = total_price

    def __str__(self):
        return f"Order(id={self.id}, customer_id={self.customer_id}, product_id={self.product_id}, quantity={self.quantity}, total_price={self.total_price})"

    def __repr__(self):
        return str(self)


class MatamazonSystem:
    """
    Main system class that stores and manages customers, suppliers, products and orders.

    The system must support:
        - Registering customers/suppliers (with unique IDs across both types).
        - Adding/updating products (must validate supplier existence).
        - Placing orders (validate product existence and stock).
        - Removing objects by ID and type (with dependency constraints).
        - Searching products by name/query and optional max price.
        - Exporting system state to a text file (customers/suppliers/products only).
        - Exporting orders to JSON grouped by supplier origin city.

    Notes:
        - The specification does not require specific internal fields. Any data structures are allowed,
          as long as the behaviors match the spec.
        - A parameterless constructor is required.
    """

    def __init__(self):
        self.customers = {}
        self.suppliers = {}
        self.products = {}
        self.orders = {}

        # for handling the remove_object:
        self.customer_orders = {}  # customer_id -> set of order_ids
        self.product_orders = {}  # product_id -> set of order_ids
        self.supplier_products = {}  # supplier_id -> set of product_ids

        # counter for orders id
        self.next_order_id = 1

    def register_entity(self, entity, is_customer):
        """
        Register a Customer or Supplier in the system.

        Args:
            entity: A Customer or Supplier object.
            is_customer (bool): True if entity is Customer, False if entity is Supplier.

        Raises:
            InvalidIdException:
                - If the entity ID is invalid.
                - If the entity ID already exists in the system (note: IDs must be unique across
                  customers AND suppliers).
        """
        if not isinstance(entity, Customer) and not isinstance(entity, Supplier):
            raise InvalidIdException("Entity must be a Customer or Supplier.")
        if is_customer:
            if entity.id not in self.customers:
                self.customers[entity.id] = entity
                self.customer_orders[entity.id] = set()
            else:
                raise InvalidIdException("Customer ID already exists in the system.")
        else:
            if entity.id not in self.suppliers:
                self.suppliers[entity.id] = entity
                self.supplier_products[entity.id] = set()
            else:
                raise InvalidIdException("Supplier ID already exists in the system.")

    def add_or_update_product(self, product):
        """
        Add a new product or update an existing product.

        Behavior:
            - If product does not exist in system: add it.
            - If product exists:
                - It must belong to the same supplier as the existing one (same supplier_id),
                  otherwise raise InvalidIdException.
                - Update the stored product's fields according to the new product.

        Args:
            product: A Product object.

        Raises:
            InvalidIdException:
                - If the supplier_id does not exist in the system.
                - If attempting to update a product but supplier_id differs from the existing product.
        """
        if not isinstance(product, Product):
            raise InvalidIdException("The provided entity is not a valid Product instance")
        if product.supplier_id not in self.suppliers:
            raise InvalidIdException("Supplier ID does not exist in the system.")

        if product.id not in self.products:
            self.products[product.id] = product
            self.supplier_products[product.supplier_id].add(product.id)
            self.product_orders[product.id] = set()
        elif self.products[product.id].supplier_id != product.supplier_id:
            raise InvalidIdException(
                "Attempting to update a product but supplier_id differs from the existing product.")
        else:
            self.products[product.id] = product

    def place_order(self, customer_id, product_id, quantity=1):
        """
        Place an order for a product by a customer.

        Args:
            customer_id (int): Customer ID.
            product_id (int): Product ID.
            quantity (int, optional): Quantity to order. Defaults to 1.

        Returns:
            str: Status message according to specification:
                - "The order has been accepted in the system"
                - "The product does not exist in the system"
                - "The quantity requested for this product is greater than the quantity in stock"

        Behavior:
            - If product does not exist: return the relevant message.
            - If quantity requested > stock: return the relevant message.
            - Otherwise:
                - Decrease product stock by quantity.
                - Create a new Order with an auto-incremented system ID (starting at 1).
                - Store the order in the system.
                - Return success message.

        Notes:
            - The specification assumes quantity is an integer.
        """
        if customer_id not in self.customers:
            raise InvalidIdException("Customer ID does not exist in the system.")
        if product_id not in self.products:
            return "The product does not exist in the system"
        if quantity > self.products[product_id].quantity:
            return "The quantity requested for this product is greater than the quantity in stock"

        self.products[product_id].quantity -= quantity
        new_order = Order(self.next_order_id, customer_id, product_id, quantity,
                          quantity * self.products[product_id].price)
        self.next_order_id += 1
        self.orders[new_order.id] = new_order
        self.customer_orders[customer_id].add(new_order.id)
        self.product_orders[product_id].add(new_order.id)
        return "The order has been accepted in the system"

    def remove_object(self, _id, class_type):
        """
        Remove an object from the system by ID and type.

        Args:
            _id (int): Object ID to remove.
            class_type (str): One of: "Customer", "Supplier", "Product", "Order"
                              (exact casing/spelling per assignment).

        Returns:
            int | None:
                - If removing an Order: return the ordered quantity of that order (to restore stock).
                - Otherwise: no return value required.

        Raises:
            InvalidIdException:
                - If _id is not a valid non-negative integer.
                - If attempting to remove a Customer/Supplier/Product that still has dependent orders
                  in the system (i.e., orders that were not removed).
                - Additional InvalidIdException conditions as required by specification.
        """
        if not isinstance(_id, int) or _id < 0:
            raise InvalidIdException("ID must be a non-negative integer.")
        class_type = class_type.lower().strip()

        if class_type == "customer":
            if _id not in self.customers:
                raise InvalidIdException("Customer ID does not exist in the system.")
            if len(self.customer_orders[_id]) > 0:
                raise InvalidIdException("Cannot remove customer with existing order.")
            self.customer_orders.pop(_id, None)
            del self.customers[_id]

        elif class_type == "supplier":
            if _id not in self.suppliers:
                raise InvalidIdException("Supplier ID does not exist in the system.")
            if len(self.supplier_products[_id]) > 0:
                raise InvalidIdException("Cannot remove supplier with existing product.")
            self.supplier_products.pop(_id, None)
            del self.suppliers[_id]

        elif class_type == "product":
            if _id not in self.products:
                raise InvalidIdException("Product ID does not exist in the system.")
            if len(self.product_orders[_id]) > 0:
                raise InvalidIdException("Cannot remove product with existing order.")
            product = self.products[_id]
            self.product_orders.pop(_id, None)
            self.supplier_products[product.supplier_id].remove(_id)
            del self.products[_id]

        else:  # has to be an order
            if _id not in self.orders:
                raise InvalidIdException("Order ID does not exist in the system.")
            order = self.orders[_id]
            self.products[order.product_id].quantity += order.quantity
            self.product_orders[order.product_id].remove(_id)
            self.customer_orders[order.customer_id].remove(_id)
            del self.orders[_id]
            return order.quantity

        return None

    def search_products(self, query, max_price=None):
        """
        Search products by query in the product name, and optionally filter by max_price.

        Args:
            query (str): Product name or part of product name.
            max_price (float, optional): If provided, only return products with price <= max_price.

        Returns:
            list[Product]:
                - Products that match the query and have quantity != 0,
                - Sorted by ascending price.
                - If no matching products exist, return an empty list.
        """
        list_products = []
        for cur_product in self.products.values():
            if query in cur_product.name and cur_product.quantity != 0:
                if max_price is None or cur_product.price <= max_price:
                    list_products.append(cur_product)
        return sorted(list_products)

    def export_system_to_file(self, path):
        """
        Export system state (customers, suppliers, products) to a text file.

        Args:
            path (str): Output file path.

        Behavior:
            - Write each object on its own line, using the object's print/str representation.
            - Orders must NOT be included.
            - No constraint on the ordering of objects in the output.

        Raises:
            OSError (or any file-open exception): Must be propagated to the caller.
        """
        # if open fails then the error will be propagated to the caller
        with open(path, "w") as f:
            for cur_customer in self.customers.values():
                print(cur_customer, file=f)
            for cur_supplier in self.suppliers.values():
                print(cur_supplier, file=f)
            for cur_product in self.products.values():
                print(cur_product, file=f)

    def export_orders(self, out_file):
        """
        Export orders in JSON format grouped by origin city.

        Args:
            out_file (file-like)

        Behavior (per specification):
            - Produce a JSON object where:
                - Keys: origin city (supplier city) for each order.
                - Values: list of strings representing orders (format as specified in section 4.1.4).
            - Order lists can be in any order.
            - No requirement on key ordering.

        Raises:
            Any exception during writing: Must be propagated to the caller.

        Notes:
            - The order origin city is the supplier city of the ordered product.
        """
        city_orders = {}
        for cur_order in self.orders.values():
            product = self.products[cur_order.product_id]
            supplier = self.suppliers[product.supplier_id]
            city = supplier.city
            if city not in city_orders:
                city_orders[city] = []
            city_orders[city].append(str(cur_order))
        json.dump(city_orders, out_file)


def load_system_from_file(path):
    """
    Load a MatamazonSystem from an input file.

    Args:
        path (str): Path to a text file containing customers, suppliers and products.

    Returns:
        MatamazonSystem: Initialized system with the data found in the file.

    Behavior:
        - The file lines contain objects in the format produced by export_system_to_file (section 4.2).
        - Lines may appear in any order (e.g., product lines can appear before supplier lines).
        - Illegal lines may be ignored.
        - If an exception occurs during the creation of any required object due to invalid data,
          the function should stop and propagate the exception (as specified).

    Notes:
        - The assignment hints that eval() may be used.
    """
    matamazonSystem = MatamazonSystem()
    lines = []
    with open(path, "r") as f:
        lines = f.readlines()
    for line in lines:
        try:
            entity = eval(line)
        except (SyntaxError, NameError, TypeError):
            continue
        if isinstance(entity, (Supplier, Customer)):
            is_customer = True
            if isinstance(entity, Supplier):
                is_customer = False
            matamazonSystem.register_entity(entity, is_customer)
        else:  # ignore the line if error or Product - will do in next for loop.
            pass
    for line in lines:
        try:
            entity = eval(line)
        except (SyntaxError, NameError, TypeError):
            continue
        if isinstance(entity, Product):
            matamazonSystem.add_or_update_product(entity)
        else:  # ignore the line if error
            pass
    return matamazonSystem


# creating our parser that inherits the argparser, which overrides his error method to adjust to HW error message
class MatamazonParser(argparse.ArgumentParser):
    def error(self, message):
        sys.stderr.write("Usage: python3 matamazon.py -l <matamazon_log> -s <matamazon_system> -o <output_file> -os <out_matamazon_system>")
        sys.exit(1)


def main():
    # using our mataamzon parser
    parser = MatamazonParser()

    # requiring the log text flag according to the script assignment and adding all other flags as arguments
    parser.add_argument('-l', required=True)
    parser.add_argument('-s')
    parser.add_argument('-o')
    parser.add_argument('-os')

    # getting the arguments of each flag from the cmd
    args = parser.parse_args()

    # starting the script implementation
    try:
        if args.s is not None:
            system = load_system_from_file(args.s)
        else:
            system = MatamazonSystem()

        with open(args.l, "r") as log_file:
            for line in log_file:
                parts = line.split()
                cmd = parts[0]

                if cmd == "register":
                    entity = parts[1].strip().lower()
                    entity_id = int(parts[2])
                    name = parts[3].replace("_", " ")
                    city = parts[4].replace("_", " ")
                    address = parts[5].replace("_", " ")

                    if entity == "supplier":
                        entity = Supplier(entity_id, name, city, address)
                        system.register_entity(entity, False)
                    else:
                        entity = Customer(entity_id, name, city, address)
                        system.register_entity(entity, True)

                elif cmd == "add" or cmd == "update":
                    product_id = int(parts[1])
                    name = parts[2].replace("_", " ")
                    price = float(parts[3])
                    supplier_id = int(parts[4])
                    quantity = int(parts[5])

                    product = Product(product_id, name, price, supplier_id, quantity)
                    system.add_or_update_product(product)

                elif cmd == "order":
                    costumer_id = int(parts[1])
                    product_id = int(parts[2])

                    if len(parts) == 4:
                        quantity = int(parts[3])
                        system.place_order(costumer_id, product_id, quantity)
                    else:
                        system.place_order(costumer_id, product_id)

                elif cmd == "remove":
                    _id = int(parts[2])
                    class_type = parts[1]

                    system.remove_object(_id, class_type)

                else:  # search
                    query = parts[1].replace("_", " ")

                    if len(parts) == 3:
                        max_price = float(parts[2])
                        result = system.search_products(query, max_price)
                    else:
                        result = system.search_products(query)
                    print(result)

        if args.o is not None:
            with open(args.o, 'w') as output_file:
                system.export_orders(output_file)
        else:
            system.export_orders(sys.stdout)

        if args.os is not None:
            system.export_system_to_file(args.os)

    except Exception:
        print("The matamazon script has encountered an error")
        sys.exit(1)


if __name__ == "__main__":
    main()

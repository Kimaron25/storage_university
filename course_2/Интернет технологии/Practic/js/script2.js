const car = {
    brand: "Toyota",
    model: "Camry", 
    year: 2022,
    
    getInfo: function() {
        console.log(`Машина: ${this.brand} ${this.model}, год ${this.year}`);
    },
    
    get age() {
        const currentYear = new Date().getFullYear();
        return currentYear - this.year;
    },
    
    set age(value) {
        console.log("Нельзя напрямую изменить возраст");
    }
};

console.log("Возраст машины:", car.age, "лет"); 
car.age = 5; 
console.log("Возраст машины после попытки изменения:", car.age, "лет");
car.getInfo();

console.log("\n" + "=".repeat(50) + "\n");


const usersMap = new Map();

function User(name,age,email,city)
{
    this.name =name;
    this.age = age;
    this.email = email;
    this.city = city;
}
const user1 = new User("Алексей",28,"alexey@example.com", "Москва");
const user2 = new User("Алексей",28,"alexey@example.com", "Москва");
const user3 = new User("Алексей",28,"alexey@example.com", "Москва");

/*const user1 = {
    name: "Алексей",
    age: 28,
    email: "alexey@example.com", 
    city: "Москва"
};

const user2 = {
    name: "Мария", 
    age: 25,
    email: "maria@example.com",
    city: "Санкт-Петербург"
};

const user3 = {
    name: "Иван",
    age: 32, 
    email: "ivan@example.com",
    city: "Новосибирск"
};
*/
usersMap.set("alexey", user1);
usersMap.set("maria", user2); 
usersMap.set("ivan", user3);

console.log("Все пользователи в Map:");
usersMap.forEach((user, username) => {
    console.log(`Ключ: ${username}`, user);
});

console.log("\n" + "=".repeat(50) + "\n");



User.prototype.increaseAge = function() {
    if (this.age !== undefined) {
        this.age += 1;
        console.log(` ${this.name || 'Пользователь'}: теперь ${this.age} лет`);
    }
};


console.log("Увеличиваем возраст пользователям:");
usersMap.forEach(user => {
    user.increaseAge();
});

console.log("\nИтоговый возраст пользователей:");
usersMap.forEach(user => {
    console.log(`  ${user.name}: ${user.age} лет`);
});
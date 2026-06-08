
export class User {
    name;
    #password; 

    constructor(name, password) {
        this.name = name;
        this.#password = password;
    }

    
    checkPassword(pass) {
        return this.#password === pass;
    }

    
    getPassword() {
        return '***';
    }
}


export class Admin extends User {
    static role = 'admin'; 

    constructor(name, password) {
        super(name, password);
    }

    
    resetPassword() {
        const newPassword = Math.random().toString(36).slice(-8) + 
                           Math.random().toString(36).slice(-8).toUpperCase();
        
        return new Admin(this.name, newPassword);
    }

    
    static isAdmin(user) {
        return user instanceof Admin;
    }
}


export function demonstrateClasses() {
    console.log('=== Демонстрация работы классов ===');

    
    const user = new User('Иван', 'password123');
    const admin = new Admin('Администратор', 'admin123');

    
    console.log('Проверка пароля пользователя:', user.checkPassword('password123')); 
    console.log('Проверка пароля пользователя:', user.checkPassword('wrong')); 
    console.log('Проверка пароля админа:', admin.checkPassword('admin123')); 

    
    const newAdmin = admin.resetPassword();
    console.log('Админ с новым паролем создан:', newAdmin.name);
    console.log('Новый пароль (скрыт):', newAdmin.getPassword());

    
    console.log('Роль админа:', Admin.role); 

    
    console.log('user является админом?', Admin.isAdmin(user)); 
    console.log('admin является админом?', Admin.isAdmin(admin)); 
    console.log('newAdmin является админом?', Admin.isAdmin(newAdmin)); 

    return { user, admin, newAdmin };
}


demonstrateClasses();
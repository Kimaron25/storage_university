import { demonstrateClasses } from './user.js';


document.addEventListener('DOMContentLoaded', function() {
    const form = document.getElementById('loginForm');
    const messageDiv = document.getElementById('message');

    
    const createUserClickEvent = (action) => {
        return new CustomEvent('userclick', {
            detail: {
                timestamp: new Date().toISOString(),
                element: 'loginForm',
                action: action,
                userAgent: navigator.userAgent
            }
        });
    };

    
    form.addEventListener('submit', function(e) {
        e.preventDefault(); 

        
        const email = form.email.value.trim();
        const password = form.pass.value.trim();

        
        if (!isValidEmail(email)) {
            showMessage('Пожалуйста, введите корректный email (должен содержать @)!', 'error');
            
            
            document.body.dispatchEvent(createUserClickEvent('form_validation_error'));
            return;
        }

        
        sendData(email, password)
            .then(result => {
                showMessage(result.message, 'success');
                
                
                document.body.dispatchEvent(createUserClickEvent('form_submit_success'));
                
                
                form.reset();
                
                
                console.log('\n=== После отправки формы ===');
                demonstrateClasses();
            })
            .catch(error => {
                showMessage(error.message, 'error');
                
                
                document.body.dispatchEvent(createUserClickEvent('form_submit_error'));
            });
    });

    
    function isValidEmail(email) {
        return email.includes('@') && email.length > 3;
    }

    
    function sendData(email, password) {
        return new Promise((resolve, reject) => {
            
            showMessage('Отправка данных на сервер...', 'success');
            
            
            setTimeout(() => {
                
                if (email && password) {
                    
                    if (Math.random() < 0.1) {
                        reject({
                            success: false,
                            message: 'Ошибка сервера: попробуйте еще раз'
                        });
                        return;
                    }
                    
                    resolve({
                        success: true,
                        message: `Данные успешно отправлены! Email: ${email}`,
                        email: email,
                        timestamp: new Date().toISOString()
                    });
                } else {
                    reject({
                        success: false,
                        message: 'Ошибка: заполните все поля!'
                    });
                }
            }, 1000); 
        });
    }

    
    function showMessage(text, type) {
        messageDiv.textContent = text;
        messageDiv.className = `message ${type}`;
        messageDiv.style.display = 'block';
        
        
        setTimeout(() => {
            if (messageDiv.style.display === 'block') {
                messageDiv.style.display = 'none';
            }
        }, type === 'error' ? 5000 : 3000);
    }

    
    document.body.addEventListener('userclick', e => {
        console.log('Пользовательское событие зафиксировано:', e.detail);
        
        
        const eventTime = new Date(e.detail.timestamp).toLocaleTimeString();
        console.log(`Событие "${e.detail.action}" произошло в ${eventTime}`);
        
        
        if (e.detail.action === 'form_submit_success') {
            console.log('Форма успешно отправлена!');
        }
    });

    
    form.querySelector('button').addEventListener('click', () => {
        document.body.dispatchEvent(createUserClickEvent('button_click'));
    });

    
    form.querySelectorAll('input').forEach(input => {
        input.addEventListener('input', () => {
            document.body.dispatchEvent(createUserClickEvent('form_input_change'));
        });
    });

    console.log('Форма инициализирована. Модули загружены.');
});
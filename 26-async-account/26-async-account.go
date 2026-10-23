package main

import (
	"errors"
	"fmt"
)

type Account struct {
	balance int
}

func (account *Account) delta(amount int) error {
	if amount >= 0 {
		account.balance += amount
		return nil
	}
	if account.balance < -amount {
		return errors.New("negative balance")
	}
	account.balance += amount
	return nil
}

type AccountAsync struct {
	Account
	balance chan int
	delta   chan int
	err     chan error
}

func NewAccountAsync(balance int) *AccountAsync {
	return &AccountAsync{
		Account: Account{balance: balance},
		balance: make(chan int),
		delta:   make(chan int),
		err:     make(chan error, 1),
	}
}

func (a *AccountAsync) Run() {
	var delta int
	var err error
	for {
		select {
		case delta = <-a.delta:
			err = a.Account.delta(delta)
			a.err <- err
		case a.balance <- a.Account.balance:
		}
	}
}

func (a *AccountAsync) Deposit(amount int) error {
	a.delta <- amount
	return <-a.err
}

func (a *AccountAsync) Withdraw(amount int) error {
	a.delta <- -amount
	return <-a.err
}

func (a *AccountAsync) Balance() int { return <-a.balance }

func main() {
	account := NewAccountAsync(100)
	go account.Run()

	fmt.Println(account.Balance())
	_ = account.Deposit(7)
	fmt.Println(account.Balance())
}

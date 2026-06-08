package com.example.demo.repository;

import com.example.demo.model.Booking;
import org.springframework.data.jpa.repository.JpaRepository;
import org.springframework.data.jpa.repository.Query;
import org.springframework.data.repository.query.Param;
import org.springframework.stereotype.Repository;

import java.time.LocalDate;
import java.time.LocalTime;
import java.util.List;

@Repository
public interface BookingRepository extends JpaRepository<Booking, Long> {

    // Найти все бронирования для определенной фотозоны
    List<Booking> findByZoneId(Long zoneId);

    // Найти бронирования по дате
    List<Booking> findByBookingDate(LocalDate date);

    // Найти бронирования по клиенту
    List<Booking> findByClientPhone(String clientPhone);

    // Найти будущие бронирования
    @Query("SELECT b FROM Booking b WHERE b.bookingDate >= :today ORDER BY b.bookingDate, b.bookingTime")
    List<Booking> findUpcomingBookings(@Param("today") LocalDate today);

    // Найти прошедшие бронирования
    @Query("SELECT b FROM Booking b WHERE b.bookingDate < :today ORDER BY b.bookingDate DESC, b.bookingTime DESC")
    List<Booking> findPastBookings(@Param("today") LocalDate today);

    // Проверить, занята ли фотозона в определенное время
    @Query("SELECT COUNT(b) > 0 FROM Booking b WHERE b.zone.id = :zoneId AND b.bookingDate = :date AND b.bookingTime = :time")
    boolean isZoneBooked(@Param("zoneId") Long zoneId,
                         @Param("date") LocalDate date,
                         @Param("time") LocalTime time);

    // Найти все бронирования в диапазоне дат
    @Query("SELECT b FROM Booking b WHERE b.bookingDate BETWEEN :startDate AND :endDate ORDER BY b.bookingDate, b.bookingTime")
    List<Booking> findBookingsBetweenDates(@Param("startDate") LocalDate startDate,
                                           @Param("endDate") LocalDate endDate);

    // Получить общую выручку за период
    @Query("SELECT COALESCE(SUM(b.totalPrice), 0) FROM Booking b WHERE b.bookingDate BETWEEN :startDate AND :endDate")
    Double getRevenueBetweenDates(@Param("startDate") LocalDate startDate,
                                  @Param("endDate") LocalDate endDate);

    // Найти клиентов с наибольшим количеством бронирований
    @Query("SELECT b.clientName, b.clientPhone, COUNT(b) as bookingCount, SUM(b.totalPrice) as totalSpent " +
            "FROM Booking b GROUP BY b.clientName, b.clientPhone ORDER BY totalSpent DESC")
    List<Object[]> findTopClients();

    // НОВЫЙ МЕТОД: Найти все бронирования с загруженными фотозонами (JOIN FETCH)
    @Query("SELECT DISTINCT b FROM Booking b LEFT JOIN FETCH b.zone ORDER BY b.bookingDate DESC, b.bookingTime DESC")
    List<Booking> findAllWithZone();
}
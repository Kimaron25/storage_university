package com.example.demo.service;  // ← ИЗМЕНИТЕ ПАКЕТ!

import com.example.demo.model.PhotoZone;  // ← ИЗМЕНИТЕ ИМПОРТЫ!
import com.example.demo.repository.PhotoZoneRepository;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.stereotype.Service;
import java.util.List;

@Service
public class PhotoZoneService {

    @Autowired
    private PhotoZoneRepository photoZoneRepository;

    public List<PhotoZone> getAllZones() {
        return photoZoneRepository.findAll();
    }

    public PhotoZone getZoneById(Long id) {
        return photoZoneRepository.findById(id).orElse(null);
    }

    public PhotoZone createZone(PhotoZone zone) {
        return photoZoneRepository.save(zone);
    }

    public PhotoZone updateZone(Long id, PhotoZone zoneDetails) {
        PhotoZone zone = photoZoneRepository.findById(id).orElse(null);
        if (zone != null) {
            zone.setName(zoneDetails.getName());
            zone.setDescription(zoneDetails.getDescription());
            zone.setLocation(zoneDetails.getLocation());
            zone.setPricePerHour(zoneDetails.getPricePerHour());
            return photoZoneRepository.save(zone);
        }
        return null;
    }

    public void deleteZone(Long id) {
        photoZoneRepository.deleteById(id);
    }
}
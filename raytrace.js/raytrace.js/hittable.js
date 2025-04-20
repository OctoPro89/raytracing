class hit_record
{
    constructor()
    {
        this.t = 0.0;
        this.p = new vec3(0.0, 0.0, 0.0);
        this.normal = new vec3(0.0, 0.0, 0.0);
        this.mat_ptr = null;
    }
}

class hittable_list
{
    constructor(l, n)
    {
        this.list = l;
        this.list_size = n;
    }

    hit(r, t_min, t_max, rec)
    {
        let temp_rec = new hit_record();
        let hit_anything = false;
        let closest_so_far = t_max;
        for (let i = 0; i < this.list_size; ++i)
        {
            let ret_val = this.list[i].hit(r, t_min, closest_so_far);
            temp_rec = ret_val.record;
            if (ret_val.result)
            {
                hit_anything = true;
                closest_so_far = temp_rec.t;
                rec = temp_rec;
            }
        }

        return { record: rec, hit: hit_anything };
    }

    serialize() {
        return {
            type: "hittable_list",
            list_size: this.list_size,
            list: this.list.map(obj => obj.serialize())
        };
    }

    static deserialize(obj) {
        const deserialized_list = obj.list.map(item => {
            if (item.type === "sphere") return sphere.deserialize(item);
            throw new Error("Unknown object type in hittable_list: " + item.type);
        });

        return new hittable_list(deserialized_list, obj.list_size);
    }
}